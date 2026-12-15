"""TCP live-link client for communicating with a running eod.exe instance.

Protocol (see docs/eod_live_edit_recon.txt):
  - Transport: localhost TCP (127.0.0.1:<port>)
  - Framing: u32 little-endian byte length followed by UTF-8 JSON payload
  - Request/response correlation: monotonically increasing integer "id" echoed in reply
"""

from __future__ import annotations

import json
from pathlib import Path
import socket
import struct
import threading
import time
from typing import Any, Callable

MAX_FRAME_BYTES = 16 * 1024 * 1024  # 16 MiB safety cap


class LiveLinkError(RuntimeError):
    """Base error for live-link client failures."""


class LiveLinkTimeoutError(LiveLinkError, TimeoutError):
    """Raised when a socket connect/send/recv exceeds the configured timeout."""


class LiveLinkProtocolError(LiveLinkError):
    """Raised on malformed length prefixes, oversized frames, or invalid JSON."""


class LiveLinkRemoteError(LiveLinkError):
    """Raised when eod.exe replies with {"ok": false, "err": "..."}."""

    def __init__(self, message: str, response: dict[str, Any] | None = None) -> None:
        super().__init__(message)
        self.err = message
        self.response = response or {}


def encode_frame(payload: dict[str, Any]) -> bytes:
    """Serialize a JSON-compatible dict into a u32-LE length-prefixed UTF-8 frame."""
    raw = json.dumps(payload, separators=(",", ":"), allow_nan=False).encode("utf-8")
    if len(raw) > MAX_FRAME_BYTES:
        raise LiveLinkProtocolError(f"Outgoing frame too large: {len(raw)} bytes")
    return struct.pack("<I", len(raw)) + raw


def recv_exact(sock: socket.socket, n: int) -> bytes:
    """Read exactly n bytes from sock or raise EOFError / socket.timeout."""
    buf = bytearray()
    while len(buf) < n:
        chunk = sock.recv(n - len(buf))
        if not chunk:
            raise EOFError("Live-link peer closed connection")
        buf.extend(chunk)
    return bytes(buf)


def recv_frame(sock: socket.socket) -> dict[str, Any]:
    """Read one u32-LE length-prefixed UTF-8 JSON object from sock."""
    header = recv_exact(sock, 4)
    (length,) = struct.unpack("<I", header)
    if length == 0 or length > MAX_FRAME_BYTES:
        raise LiveLinkProtocolError(f"Invalid incoming frame length: {length}")
    raw = recv_exact(sock, length)
    try:
        obj = json.loads(raw.decode("utf-8"))
    except (UnicodeDecodeError, json.JSONDecodeError) as exc:
        raise LiveLinkProtocolError(f"Invalid JSON frame: {exc}") from exc
    if not isinstance(obj, dict):
        raise LiveLinkProtocolError(f"Expected JSON object frame, got {type(obj).__name__}")
    return obj


class LiveLinkClient:
    """Synchronous, thread-safe TCP client for eod.exe live editing."""

    def __init__(
        self,
        port: int,
        host: str = "127.0.0.1",
        *,
        timeout: float = 5.0,
        auto_reconnect: bool = True,
        reconnect_attempts: int = 2,
        reconnect_delay: float = 0.05,
        raise_on_error: bool = True,
    ) -> None:
        self.host = str(host)
        self.port = int(port)
        self.timeout = float(timeout)
        self.auto_reconnect = bool(auto_reconnect)
        self.reconnect_attempts = max(1, int(reconnect_attempts))
        self.reconnect_delay = max(0.0, float(reconnect_delay))
        self.raise_on_error = bool(raise_on_error)

        self._sock: socket.socket | None = None
        self._lock = threading.RLock()
        self._next_id = 1
        self._unsolicited: list[dict[str, Any]] = []

        # Debounced map.load state
        self._debounce_lock = threading.Lock()
        self._debounce_timer: threading.Timer | None = None
        self._pending_map_load: tuple[str, str, Callable[[dict[str, Any] | None, Exception | None], None] | None] | None = None

    @property
    def is_connected(self) -> bool:
        with self._lock:
            return self._sock is not None

    def connect(self) -> None:
        """Open (or reopen) the TCP connection to eod.exe."""
        with self._lock:
            self._close_socket_unlocked()
            try:
                sock = socket.create_connection((self.host, self.port), timeout=self.timeout)
                sock.settimeout(self.timeout)
                try:
                    sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
                except OSError:
                    pass
                self._sock = sock
            except socket.timeout as exc:
                raise LiveLinkTimeoutError(f"Timed out connecting to {self.host}:{self.port}") from exc
            except OSError as exc:
                raise LiveLinkError(f"Failed to connect to {self.host}:{self.port}: {exc}") from exc

    def _close_socket_unlocked(self) -> None:
        if self._sock is not None:
            try:
                self._sock.close()
            except OSError:
                pass
            self._sock = None

    def close(self) -> None:
        """Cancel pending debounced loads and close the TCP socket."""
        self.cancel_pending_map_load()
        with self._lock:
            self._close_socket_unlocked()

    def __enter__(self) -> "LiveLinkClient":
        self.connect()
        return self

    def __exit__(self, exc_type: Any, exc: Any, tb: Any) -> None:
        self.close()

    def pop_unsolicited(self) -> list[dict[str, Any]]:
        """Return and clear any frames received whose id did not match an active request."""
        with self._lock:
            items = list(self._unsolicited)
            self._unsolicited.clear()
            return items

    def request(
        self,
        message: dict[str, Any],
        *,
        timeout: float | None = None,
        raise_on_error: bool | None = None,
    ) -> dict[str, Any]:
        """Send a request frame and wait for the response with matching 'id'."""
        use_timeout = self.timeout if timeout is None else float(timeout)
        check_err = self.raise_on_error if raise_on_error is None else bool(raise_on_error)

        with self._lock:
            req_id = self._next_id
            self._next_id += 1
            payload = dict(message)
            payload["id"] = req_id
            frame = encode_frame(payload)

            attempts = (self.reconnect_attempts + 1) if self.auto_reconnect else 1
            last_exc: Exception | None = None

            for attempt in range(attempts):
                try:
                    if self._sock is None:
                        if attempt > 0 or self.auto_reconnect:
                            self.connect()
                        else:
                            raise LiveLinkError("LiveLinkClient is not connected")
                    assert self._sock is not None
                    self._sock.settimeout(use_timeout)
                    self._sock.sendall(frame)
                    resp = self._recv_matching_unlocked(req_id, use_timeout)
                    if check_err and resp.get("ok") is False:
                        err_msg = str(resp.get("err") or "Unknown live-link error")
                        raise LiveLinkRemoteError(err_msg, resp)
                    return resp
                except (LiveLinkRemoteError, LiveLinkProtocolError):
                    raise
                except socket.timeout as exc:
                    self._close_socket_unlocked()
                    raise LiveLinkTimeoutError(
                        f"Timed out waiting for reply to {payload.get('t')!r} (id={req_id})"
                    ) from exc
                except (EOFError, OSError, LiveLinkError) as exc:
                    self._close_socket_unlocked()
                    last_exc = exc
                    if not self.auto_reconnect or attempt + 1 >= attempts:
                        if isinstance(exc, LiveLinkError):
                            raise
                        raise LiveLinkError(f"Live-link I/O error: {exc}") from exc
                    if self.reconnect_delay > 0.0:
                        time.sleep(self.reconnect_delay)

            raise LiveLinkError(f"Live-link request failed: {last_exc}")

    def _recv_matching_unlocked(self, req_id: int, timeout: float) -> dict[str, Any]:
        assert self._sock is not None
        deadline = time.monotonic() + timeout
        while True:
            remaining = deadline - time.monotonic()
            if remaining <= 0.0:
                raise socket.timeout("deadline expired")
            self._sock.settimeout(remaining)
            frame = recv_frame(self._sock)
            if frame.get("id") == req_id:
                return frame
            self._unsolicited.append(frame)

    # ------------------------------------------------------------------
    # High-level protocol methods
    # ------------------------------------------------------------------

    def hello(self, ver: int = 1) -> dict[str, Any]:
        return self.request({"t": "hello", "ver": int(ver)})

    def state(self) -> dict[str, Any]:
        return self.request({"t": "state"})

    def set_pause(self, paused: bool) -> dict[str, Any]:
        return self.request({"t": "sim", "pause": 1 if paused else 0})

    def step(self, n: int = 1) -> dict[str, Any]:
        steps = int(n)
        if steps < 1:
            raise ValueError("step(n) requires n >= 1")
        return self.request({"t": "sim", "step": steps})

    def load_map(self, path: str | Path, expect_sha: str = "") -> dict[str, Any]:
        msg: dict[str, Any] = {"t": "map.load", "path": str(path)}
        if expect_sha:
            msg["expect_sha"] = str(expect_sha)
        else:
            msg["expect_sha"] = ""
        return self.request(msg)

    def set_car_pose(
        self,
        slot: int,
        pos: tuple[float, float, float] | list[float],
        yaw: float,
        vel: tuple[float, float, float] | list[float] = (0.0, 0.0, 0.0),
    ) -> dict[str, Any]:
        if len(pos) != 3 or len(vel) != 3:
            raise ValueError("pos and vel must be 3-element sequences")
        return self.request(
            {
                "t": "car.pose",
                "slot": int(slot),
                "pos": [float(pos[0]), float(pos[1]), float(pos[2])],
                "yaw": float(yaw),
                "vel": [float(vel[0]), float(vel[1]), float(vel[2])],
            }
        )

    def reset_car(self, slot: int, mode: str = "auto") -> dict[str, Any]:
        """mode: auto | respawn (Battle respawn record) | spawn (map grid start), src/live_link.cpp car.reset."""
        return self.request({"t": "car.reset", "slot": int(slot), "mode": str(mode)})

    def unload_map(self) -> dict[str, Any]:
        """Unmount the hot-loaded PIE map layer (src/live_link.cpp map.unload)."""
        return self.request({"t": "map.unload"})

    def set_cam(self, view: int) -> dict[str, Any]:
        return self.request({"t": "cam", "view": int(view)})

    def set_freecam(self, on: bool) -> dict[str, Any]:
        return self.request({"t": "freecam", "on": 1 if on else 0})

    def set_ctl(self, **kw: Any) -> dict[str, Any]:
        msg: dict[str, Any] = {"t": "ctl"}
        msg.update(kw)
        return self.request(msg)

    # ------------------------------------------------------------------
    # Debounced map.load helper
    # ------------------------------------------------------------------

    def schedule_map_load(
        self,
        path: str | Path,
        expect_sha: str = "",
        *,
        delay_s: float = 0.15,
        callback: Callable[[dict[str, Any] | None, Exception | None], None] | None = None,
    ) -> None:
        """Debounce rapid map.load requests so only the latest edit is sent after delay_s."""
        with self._debounce_lock:
            if self._debounce_timer is not None:
                self._debounce_timer.cancel()
                self._debounce_timer = None
            self._pending_map_load = (str(path), str(expect_sha), callback)
            timer = threading.Timer(max(0.0, float(delay_s)), self._fire_debounced_map_load)
            timer.daemon = True
            self._debounce_timer = timer
            timer.start()

    def cancel_pending_map_load(self) -> None:
        """Cancel any scheduled debounced map.load."""
        with self._debounce_lock:
            if self._debounce_timer is not None:
                self._debounce_timer.cancel()
                self._debounce_timer = None
            self._pending_map_load = None

    def _fire_debounced_map_load(self) -> None:
        with self._debounce_lock:
            pending = self._pending_map_load
            self._pending_map_load = None
            self._debounce_timer = None
        if pending is None:
            return
        path, expect_sha, callback = pending
        try:
            resp = self.load_map(path, expect_sha)
        except Exception as exc:
            if callback is not None:
                callback(None, exc)
            return
        if callback is not None:
            callback(resp, None)
