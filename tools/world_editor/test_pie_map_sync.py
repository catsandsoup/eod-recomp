from __future__ import annotations

import sys
import unittest
from pathlib import Path
from unittest.mock import Mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
from pie_host import PieHostWidget


class _Host:
    _request_live_map = PieHostWidget._request_live_map
    live_hotload_map = PieHostWidget.live_hotload_map
    live_hotload_map_confirmed = PieHostWidget.live_hotload_map_confirmed

    def __init__(self) -> None:
        self._live_client = Mock()
        self.pieStatusChanged = Mock()
        self.pieLogLine = Mock()


class TestPieMapSync(unittest.TestCase):
    def setUp(self) -> None:
        self.host = _Host()
        self.sha = "a" * 64
        self.map_path = Path("revision.eodmap")

    def test_confirmed_result_requires_success_and_matching_content_hash(self) -> None:
        response = {"ok": True, "sha256": self.sha, "triangles": 2}
        self.host._live_client.load_map.return_value = response

        confirmed = self.host.live_hotload_map_confirmed(self.map_path, sha=self.sha)

        self.host._live_client.load_map.assert_called_once_with(self.map_path, expect_sha=self.sha)
        self.assertEqual(confirmed["sha256"], self.sha)
        self.assertEqual(confirmed["triangles"], 2)
        self.assertGreaterEqual(confirmed["round_trip_ms"], 0)
        self.assertNotIn("round_trip_ms", response)
        self.host.pieStatusChanged.emit.assert_called_once()

    def test_rejected_and_unconfirmed_revisions_report_failure(self) -> None:
        for response, error in (
            ({"ok": False, "error": "Invalid archive"}, "Invalid archive"),
            ({"ok": True, "sha256": "b" * 64}, "different map revision"),
            ({"ok": True}, "different map revision"),
        ):
            with self.subTest(response=response):
                self.host._live_client.load_map.return_value = response
                with self.assertRaisesRegex(RuntimeError, error):
                    self.host.live_hotload_map_confirmed(self.map_path, sha=self.sha)
        self.host.pieStatusChanged.emit.assert_not_called()

    def test_acknowledgement_from_the_previous_running_game_is_rejected(self) -> None:
        def reply_after_reconnect(*args, **kwargs):
            self.host._live_client = Mock()
            return {"ok": True, "sha256": self.sha}

        self.host._live_client.load_map.side_effect = reply_after_reconnect
        with self.assertRaisesRegex(RuntimeError, "session changed"):
            self.host.live_hotload_map_confirmed(self.map_path, sha=self.sha)
        self.host.pieStatusChanged.emit.assert_not_called()

    def test_legacy_wrapper_accepts_archive_hash_and_logs_a_failed_request(self) -> None:
        response = {"ok": True, "sha256": self.sha}
        self.host._live_client.load_map.return_value = response
        self.assertIs(self.host.live_hotload_map(self.map_path, sha="b" * 64), response)

        self.host._live_client.load_map.side_effect = RuntimeError("session timed out")
        self.assertIsNone(self.host.live_hotload_map(self.map_path))
        self.host.pieLogLine.emit.assert_called_once()


if __name__ == "__main__":
    unittest.main()
