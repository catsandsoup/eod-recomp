#!/usr/bin/env python3
"""Guest function census: live mode-slice runs and the static cross-reference.

  python tools/func_census.py run    --exe build/eod.exe --out <dir> [--only arcade_race,online_race]
  python tools/func_census.py report <dir> [--md docs/RUNTIME_AND_STATIC_AUDIT.data.md] [--json out.json]

`run` drives every mode slice LIVE (borderless fullscreen, audio on, 1080p..5K rotation; never
headless, never windowed): the AI drives the player car (EOD_AI_AUTODRIVE), weapons fire from the
start, camera views cycle (pad Triangle + EOD_CAMERA_KEYS) and the look toggles, so damage, debris,
lights and camera code run. Look stays Native Plume Classic (CLAUDE.md). Every run records the census (EOD_FUNC_CENSUS*, runtime/core/func_census.h),
the in-game monitors (EOD_TIMING_TRACE EE/GS/audio, EOD_GPU_PROF, EOD_PRESENT_TIMING, EOD_PROFILE,
EOD_HUD_TRACE, EOD_CAMERA_TRACE) and OS counters through typeperf (CPU %, clock/throttle, thermal,
GPU 3D engine utilisation, GPU memory, process CPU / private bytes).

`report` joins every <dir>/*/census*.txt with config/symbols.txt, config/hle.txt, src/ and gen/rec_*.c
(file:line), classifies legacy subsystems and fixed caps, and prints the set differences used by
docs/RUNTIME_AND_STATIC_AUDIT.md.
"""
import argparse
import collections
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent

# ----------------------------------------------------------------------------- run

BTN = {"select": 0x1, "start": 0x8, "up": 0x10, "right": 0x20, "down": 0x40, "left": 0x80,
       "l2": 0x100, "r2": 0x200, "l1": 0x400, "r1": 0x800, "triangle": 0x1000, "o": 0x2000,
       "x": 0x4000, "square": 0x8000}

# Development-keyboard camera keys (src/hle_camera.cpp): Rear, Chase, FarChase, RearChase,
# Overhead, TV, then the {0,1} / {4,5,6} / {9,7,8} cycles.
CAMERA_KEYS = [0x374, 0x375, 0x376, 0x377, 0x378, 0x37A, 0x170, 0x172, 0x173]

COUNTERS = [
    r"\Processor Information(_Total)\% Processor Time",
    r"\Processor Information(_Total)\% Processor Performance",
    r"\Processor Information(_Total)\Processor Frequency",
    r"\Processor Information(_Total)\% of Maximum Frequency",
    r"\Thermal Zone Information(*)\Temperature",
    r"\GPU Engine(*engtype_3D)\Utilization Percentage",
    r"\GPU Engine(*engtype_Copy)\Utilization Percentage",
    r"\GPU Adapter Memory(*)\Dedicated Usage",
    r"\GPU Process Memory(*)\Dedicated Usage",
    r"\Process(eod*)\% Processor Time",
    r"\Process(eod*)\Private Bytes",
]

MONITOR_ENV = dict(EOD_TIMING_TRACE="1", EOD_GPU_PROF="1", EOD_PRESENT_TIMING="1", EOD_PROFILE="1",
                   EOD_HUD_TRACE="1", EOD_CAMERA_TRACE="1", EOD_CATALOG_DUMP="1", EOD_SKIP_MOVIES="1")


VIEW_EVERY = int(os.environ.get("EOD_CENSUS_VIEW_EVERY", "240"))  # Triangle (view button) period


def pad_timeline(start, end, fire=True, camera=True, throttle=True, menu=None):
    """EOD_PAD_SCRIPT value: from `start`, hold X (throttle), tap L2 every 30 vblanks and Triangle
    (view cycle) every 240; `menu` is a list of button names tapped every 45 vblanks instead."""
    rows, last = [], None
    for t in range(start, end, 5):
        m = 0
        if menu:
            k = (t - start) // 45
            if (t - start) % 45 < 10:
                m = BTN[menu[k % len(menu)]]
        else:
            if throttle:
                m |= BTN["x"]
            if fire and (t - start) % 30 < 10:
                m |= BTN["l2"]
            if camera and (t - start) % VIEW_EVERY < 10:
                m |= BTN["triangle"]
        if m != last:
            rows.append(f"{t}:{m:x}")
            last = m
    return ",".join(rows)


def camera_keys(start, every=150):
    return ",".join(f"{start + i * every}:{k:x}" for i, k in enumerate(CAMERA_KEYS))


def action(track, event, car, ai=8, humans=1):
    return f"mode=action;track={track};event={event};car={car};paint=0;humans={humans};ai={ai}"


# Each slice: label, resolution, total frames, census start vblank and length, env, roles.
# Tracks, events, vehicles and resolutions rotate (docs/TEST_ROTATION.md): no pair repeats.
DRIVE = dict(EOD_AI_AUTODRIVE="1", EOD_CHICKENS="1", EOD_CAREER_CHEATS="1")
SCENARIOS = [
    dict(label="main_menu", res="1920x1080", frames=1900, start=700, length=900,
         env=dict(EOD_PAD_SCRIPT=pad_timeline(700, 1800, menu=["down", "down", "up", "right", "left", "down"]))),
    dict(label="career_eve", res="2560x1440", frames=3000, start=1800, length=900, card=True,
         env=dict(EOD_DIRECT_START="mode=career;place=garage",
                  EOD_PAD_SCRIPT=pad_timeline(1800, 2900, menu=["down", "right", "down", "left", "up", "right"]))),
    dict(label="arcade_race", res="3840x2160", frames=2700, start=1500, length=900,
         env=dict(DRIVE, EOD_DIRECT_START=action("Dundas", "#0", "Bus", ai=12),
                  EOD_PAD_SCRIPT=pad_timeline(1000, 2700), EOD_CAMERA_KEYS=camera_keys(1300))),
    dict(label="arcade_battle", res="5120x2880", frames=2700, start=1500, length=900,
         env=dict(DRIVE, EOD_DIRECT_START=action("Gilroy", "Battle (8 AI)", "Ambulance"),
                  EOD_PAD_SCRIPT=pad_timeline(1000, 2700), EOD_CAMERA_KEYS=camera_keys(1250, 160))),
    dict(label="arcade_derby", res="2560x1440", frames=2700, start=1500, length=900,
         env=dict(DRIVE, EOD_DIRECT_START=action("Eagan", "Demolition Derby", "Hearse"),
                  EOD_PAD_SCRIPT=pad_timeline(1000, 2700), EOD_CAMERA_KEYS=camera_keys(1200, 170))),
    # Hastings (night): burning barrels (.trk fire1 objects)
    dict(label="arcade_fire", res="2560x1440", frames=2700, start=1500, length=900,
         env=dict(DRIVE, EOD_DIRECT_START=action(os.environ.get("EOD_CENSUS_TRACK", "Hastings"), os.environ.get("EOD_CENSUS_EVENT", "#0"), os.environ.get("EOD_CENSUS_CAR", "Taxi"), ai=int(os.environ.get("EOD_CENSUS_AI", "6"))),
                  EOD_PAD_SCRIPT=pad_timeline(1000, 2700))),
    dict(label="online_lobby", res="1920x1080", frames=2400, start=1300, length=900,
         online=dict(event="No-Rules Race", track="Hampton", cars=("Limo",), guests=0)),
    dict(label="online_race", res="2560x1440", frames=4200, start=2700, length=900,
         online=dict(event="No-Rules Race", track="Dundas", cars=("Postal", "Taxi"), guests=1)),
    dict(label="online_battle", res="3840x2160", frames=4200, start=2700, length=900,
         online=dict(event="Battle (4 AI)", track="Anoka", cars=("Copcar", "Limo"), guests=1)),
    dict(label="world_editor", res="1920x1080", frames=2700, start=1500, length=900, map=True,
         env=dict(DRIVE, EOD_EDITOR_TEST="1", EOD_DIRECT_START=action("Afton", "No-Rules Race", "Postal", ai=0),
                  EOD_PAD_SCRIPT=pad_timeline(1000, 2700), EOD_CAMERA_KEYS=camera_keys(1300))),
]


def write_ini(path, res):
    w, h = res.split("x")
    path.write_text("[Video]\nDetail=maximum\nRenderer=vulkan\nFullscreen=1\n"
                    f"Width={w}\nHeight={h}\nVSync=1\nAspectRatio=display\nRenderScale=0\n"
                    "FrameSkip=1\nShowFps=1\nDrawDistance=8\n[Audio]\nEnabled=1\n")


def build_map(folder):
    """The small portable map of tests/netplay_map_fixture.py (base arena AFTON)."""
    import hashlib, io, struct, tarfile
    enc = lambda item: json.dumps(item, sort_keys=True, separators=(",", ":")).encode()
    manifest = dict(version=1, title="Census PIE", author="", base_arena="AFTON",
                    replace_retail_spawns=False, validated=False)
    roles = ("grid_starts", "battle_respawns", "checkpoints", "finish_gates", "ai_waypoints")
    glb = enc({"asset": {"version": "2.0"}})
    glb += b" " * (-len(glb) % 4)
    members = {"spawns.json": enc(dict.fromkeys(roles, [])),
               "scene.glb": struct.pack("<4sIII4s", b"glTF", 2, 20 + len(glb), len(glb), b"JSON") + glb,
               "collision.eodcol": struct.pack("<8sII", b"EODCOL1", 0, 0)}
    digest = hashlib.sha256()
    for data in (enc(manifest), *members.values()):
        digest.update(struct.pack("<Q", len(data)) + data)
    manifest["sha256"] = digest.hexdigest()
    folder.mkdir(parents=True, exist_ok=True)
    path = folder / "census.eodmap"
    with tarfile.open(path, "w", format=tarfile.USTAR_FORMAT) as package:
        for name, data in {"manifest.json": enc(manifest), **members}.items():
            entry = tarfile.TarInfo(name)
            entry.size = len(data)
            package.addfile(entry, io.BytesIO(data))
    return path


def proc_times(handle):
    import ctypes
    from ctypes import wintypes
    ft = [wintypes.FILETIME() for _ in range(4)]
    ctypes.windll.kernel32.GetProcessTimes(int(handle), *[ctypes.byref(f) for f in ft])
    sec = lambda f: ((f.dwHighDateTime << 32) | f.dwLowDateTime) / 1e7
    return sec(ft[3]), sec(ft[2])


def launch(args, out, sc, role, extra_env, census_label):
    folder = out / sc["label"] / role
    folder.mkdir(parents=True, exist_ok=True)
    write_ini(folder / "eod.ini", sc["res"])
    env = dict(os.environ, **MONITOR_ENV)
    for k in ("EOD_HEADLESS", "EOD_MUTE"):
        env.pop(k, None)
    env.update(EOD_APP_SUPPORT=str(folder / "support"), EOD_MEMCARD=str(folder / "card"),
               EOD_FUNC_CENSUS=str(folder / f"census_{census_label}.txt"),
               EOD_FUNC_CENSUS_START_VB=str(sc["start"]), EOD_FUNC_CENSUS_FRAMES=str(sc["length"]),
               EOD_FUNC_CENSUS_LABEL=census_label)
    if sc.get("card") and args.card:
        shutil.copytree(args.card, folder / "card", dirs_exist_ok=True)  # a copy, never the original
    env.update(extra_env)
    cmd = [str(args.exe), "--fullscreen", "--data", str(args.disc), "--config", str(folder / "eod.ini"),
           "--frames", str(sc["frames"])]
    if sc.get("map"):
        cmd += ["--map", str(build_map(folder / "map"))]
    log = open(folder / "game.log", "w")
    return subprocess.Popen(cmd, env=env, stdout=log, stderr=log), folder / "game.log"


def wait_log(path, pattern, timeout):
    end = time.time() + timeout
    while time.time() < end:
        m = re.search(pattern, path.read_text(errors="replace")) if path.exists() else None
        if m:
            return m
        time.sleep(0.25)
    return None


def run(args):
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    only = set(args.only.split(",")) if args.only else None
    summary = []
    for sc in SCENARIOS:
        if only and sc["label"] not in only:
            continue
        (out / sc["label"]).mkdir(exist_ok=True)
        perf = out / sc["label"] / "typeperf.csv"
        perf.unlink(missing_ok=True)
        tp = subprocess.Popen(["typeperf", *COUNTERS, "-si", "1", "-f", "CSV", "-o", str(perf), "-y"],
                              stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        t0 = time.perf_counter()
        try:
            run_slice(args, out, sc, t0, summary)
        finally:
            tp.terminate()
            try:
                tp.wait(timeout=10)
            except subprocess.TimeoutExpired:
                tp.kill()
        time.sleep(3)  # let the GPU and the display mode settle between fullscreen runs
    (out / "runs.json").write_text(json.dumps(summary, indent=1))


def run_slice(args, out, sc, t0, summary):
        procs = []
        if "online" in sc:
            o = sc["online"]
            base = dict(EOD_NETPLAY_NO_INTERNET="1", EOD_NETPLAY_NO_LAN="1", EOD_NETPLAY_TRACK=o["track"],
                        EOD_NETPLAY_TEST_EVENT=o["event"], EOD_NETPLAY_LIFECYCLE="1", EOD_NETPLAY_TEST_CHICKEN="1",
                        EOD_NETPLAY_TEST_RENDERED="1",  # live runs: honour TEST_EVENT (src/netplay_impact_fixture.h:14)
                        EOD_AI_AUTODRIVE="1", EOD_CHICKENS="1",
                        EOD_PAD_SCRIPT=pad_timeline(sc["start"] - 600, sc["frames"]),
                        EOD_CAMERA_KEYS=camera_keys(sc["start"] - 300))
            host, hlog = launch(args, out, sc, "host", dict(base, EOD_NETPLAY_AUTO="host", EOD_NETPLAY_CAR=o["cars"][0]),
                                f"{sc['label']}_host")
            procs.append(("host", host, hlog))
            if o["guests"]:
                m = wait_log(hlog, r"hosting on [^:]+:(\d+),", 90)
                if m:
                    for g in range(o["guests"]):
                        role = f"guest{g + 1}"
                        p, glog = launch(args, out, sc, role,
                                         dict(base, EOD_NETPLAY_AUTO=f"join:127.0.0.1:{m[1]}",
                                              EOD_NETPLAY_CAR=o["cars"][1 + g % (len(o["cars"]) - 1)]),
                                         f"{sc['label']}_{role}")
                        procs.append((role, p, glog))
                else:
                    print(f"{sc['label']}: host never printed its port")
        else:
            p, log = launch(args, out, sc, "solo", sc.get("env", {}), sc["label"])
            procs.append(("solo", p, log))
        for role, p, log in procs:
            try:
                rc = p.wait(timeout=args.timeout)
            except subprocess.TimeoutExpired:
                p.kill()
                rc = "timeout"
            user, kernel = proc_times(p._handle)
            summary.append(dict(label=sc["label"], role=role, rc=rc, res=sc["res"],
                                wall=round(time.perf_counter() - t0, 1), user=round(user, 1), kernel=round(kernel, 1)))
            print(json.dumps(summary[-1]), flush=True)


# ----------------------------------------------------------------------------- report

HEX = re.compile(r"\b(?:0x)?(00[1-3][0-9A-Fa-f]{5})\b")


def load_symbols():
    syms = {}
    for line in (REPO / "config/symbols.txt").read_text(errors="replace").splitlines():
        m = re.match(r"([0-9A-Fa-f]{8})\s+(\S+)(.*)", line)
        if m:
            syms[int(m[1], 16)] = (m[2], m[3].split("#", 1)[1].strip() if "#" in m[3] else "")
    return syms


def load_hle():
    hle = {}
    for n, line in enumerate((REPO / "config/hle.txt").read_text(errors="replace").splitlines(), 1):
        m = re.match(r"([0-9A-Fa-f]{8})\s+(replace|wrap|idle)?(.*)", line)
        if m:
            hle[int(m[1], 16)] = (m[2] or "replace", m[3].split("#", 1)[1].strip() if "#" in m[3] else "", n)
    return hle


GEN_HDR = re.compile(r"^/\* ([0-9A-F]{8}) ?(.*?) \((\w+), (\d+) instructions\)(?: -- (.*))? \*/")
LUI = re.compile(r"\(int32_t\)0x([0-9A-F]{1,4})0000\)")
IMM = re.compile(r"\+ (0x[0-9A-F]+|-?\d+)\)")
CALL = re.compile(r"\bf_([0-9A-F]{8})\(\);")


def index_gen():
    """addr -> dict(file, line, name, kind, n, note, calls, refs) for every generated function."""
    funcs, cur, hdr = {}, None, None
    for path in sorted((REPO / "gen").glob("rec_*.c")):
        rel = path.relative_to(REPO).as_posix()
        with open(path, errors="replace") as f:
            for n, line in enumerate(f, 1):
                h = GEN_HDR.match(line)
                if h:
                    hdr = h
                    continue
                m = re.match(r"void f_([0-9A-F]{8})(_orig)?\(void\) \{", line)
                if m:
                    a = int(m[1], 16)
                    cur = funcs[a] = dict(file=rel, line=n, orig=bool(m[2]), calls=set(), lui=set(), imm=set(),
                                          name=(hdr[2].replace("[V]", "").strip() if hdr and int(hdr[1], 16) == a else ""),
                                          kind=hdr[3] if hdr else "", n=int(hdr[4]) if hdr else 0,
                                          note=(hdr[5] or "") if hdr else "")
                    continue
                if cur is None:
                    continue
                if line.startswith("}"):
                    cur = None
                    continue
                for c in CALL.findall(line):
                    cur["calls"].add(int(c, 16))
                for v in LUI.findall(line):
                    cur["lui"].add(int(v, 16) << 16)
                for v in IMM.findall(line):
                    x = int(v, 16) if v.startswith("0x") else int(v)
                    if x >= 0x80000000:
                        x -= 1 << 32
                    if -0x8000 <= x < 0x10000:
                        cur["imm"].add(x if x < 0x8000 else x - 0x10000)
    for f in funcs.values():
        f["refs"] = {h + i for h in f["lui"] for i in f["imm"] | {0}}
        del f["lui"], f["imm"]
    return funcs


DIFF_IMPL = {}  # addr -> file:line of a C++ body run through diff_run (EOD_DIFF-checked decomp)


def index_src():
    """addr -> first (file:line) mention in src/ and runtime/, plus wrappers that feed native taps."""
    mentions, defs = {}, {}
    for root in ("src", "runtime"):
        for path in sorted((REPO / root).rglob("*.cpp")) + sorted((REPO / root).rglob("*.h")):
            rel = path.relative_to(REPO).as_posix()
            text = path.read_text(errors="replace")
            for n, line in enumerate(text.splitlines(), 1):
                for a in re.findall(r"f_([0-9A-F]{8})\b", line):
                    mentions.setdefault(int(a, 16), f"{rel}:{n}")
                for a in re.findall(r"diff_run\(0x([0-9A-Fa-f]{6,8})", line):
                    DIFF_IMPL.setdefault(int(a, 16), f"{rel}:{n}")
                m = re.match(r'\s*(?:extern "C" )?void f_([0-9A-F]{8})\s*\(\s*(?:void)?\s*\)\s*\{', line)
                if m:
                    defs[int(m[1], 16)] = (rel, n)
    taps = {}
    for a, (rel, n) in defs.items():
        lines = (REPO / rel).read_text(errors="replace").splitlines()[n - 1:n + 160]
        depth, body = 0, []
        for line in lines:
            body.append(line)
            depth += line.count("{") - line.count("}")
            if depth <= 0 and len(body) > 1:
                break
        b = "\n".join(body)
        taps[a] = bool(re.search(r"\bnative(?:_\w+)?::|\bremaster::|\bnative_feed|\bplume", b))
    return mentions, defs, taps


def docs_ready():
    """Addresses listed as 'Decompiled — Ready' (not wired) in the decomp ledgers (tag docs-archive)."""
    ready = {}
    names = subprocess.run(["git", "ls-tree", "--name-only", "docs-archive", "docs/"], cwd=REPO,
                           capture_output=True, text=True).stdout.split()
    for name in (n for n in names if n.endswith(".md")):
        text = subprocess.run(["git", "show", f"docs-archive:{name}"], cwd=REPO, capture_output=True,
                              text=True, encoding="utf-8", errors="replace").stdout
        path = Path(name)
        for n, line in enumerate(text.splitlines(), 1):
            if "Ready" in line and line.startswith("|"):
                m = re.match(r"\|\s*`?0x([0-9A-Fa-f]{6,8})`?", line)
                if m:
                    ready.setdefault(int(m[1], 16), f"docs-archive:docs/{path.name}:{n}")
    return ready


# Fixed caps / hardware sinks (git show docs-archive:docs/PS2_LIMITS.md, DECOMP_GRAPHICS_LEDGER.md, COLLISION_AND_BOUNDARIES.md).
CAPS = [
    ("20-car visual list 0x3D1C90", 0x3D1C90, 0x3D1CE0),
    ("20-slot participant table 0x447458", 0x447458, 0x4474A8),
    ("512 texture slots *(0x4D2D30)", 0x4D2D30, 0x4D2D34),
    ("512 draw buckets 0x4C96D0 / layers 0x4CD4B8", 0x4C96C4, 0x4C96D4),
    ("broadphase 512 nodes 0x48D2B0 / 100x100 grid", 0x48D2B0, 0x48D2BC),
    ("phob node cap *(0x3CF134)", 0x3CF134, 0x3CF138),
    ("active entities 512 0x3CDBE8", 0x3CDAE4, 0x3CDAE8),
    ("contact pool 0x3CE3E8", 0x3CE3E8, 0x3CE3F4),
    ("SCOL terrain 0x3D2098", 0x3D2098, 0x3D209C),
    ("DMA packet manager *(0x3E5978)", 0x3E5978, 0x3E597C),
    ("Eve table 0x3C4D08 (0x84 stride)", 0x3C4D08, 0x3C4D08 + 0x84 * 16),
    ("pad/player event words 0x4473D8", 0x4473D8, 0x447458),
    ("cheat / weapon flags 0x3C4190", 0x3C4190, 0x3C4194),
    ("camera view table 0x48CB90", 0x48CB90, 0x48CD90),
    ("world entity table 20 0x3CE4F8 / count 0x3CE548", 0x3CE4F8, 0x3CE54C),
    ("draw distance far 0x495D58", 0x495D58, 0x495D5C),
]
PACKERS = {0x366D30: "DMA packet alloc", 0x366CD0: "DMA packet close", 0x3620A8: "VIF/GIF packet", 0x35DA30: "shadow RT 320x512"}
UI_RANGE = (0x240000, 0x2C8000)  # LAYT/IMAG widget engine, front end, car chooser (docs-archive:docs/EOD_2026_MASTER_ARCHITECTURE.md)
RX = dict(
    gs_vu=re.compile(r"\b(GS|Gs|VIF|Vif|VU1|Vu1|DMA|Dma|Packet|Gif|GIF|Tex(?:ture)?Upload|Mpg|Microprog)", re.I),
    eve=re.compile(r"Eve|Career|Garage|Dealer|Calendar|Upgrade|Rank|Money|Profile|Save", re.I),
    ui=re.compile(r"Menu|LAYT|IMAG|Layout|Widget|Frontend|FrontEnd|Hud|Font|Text", re.I),
    audio=re.compile(r"Sound|Sfx|SFX|Voice|Spu|SPU|Audio|Music|Stream", re.I),
    net=re.compile(r"Net|Online|Lobby|Player|Peer", re.I),
)


def classify(a, g, syms, packers_reach):
    name = (syms.get(a, ("", ""))[0] + " " + syms.get(a, ("", ""))[1] + " " + (g or {}).get("name", "") + " "
            + (g or {}).get("note", ""))
    tags = set()
    if a in PACKERS or (g and g["calls"] & PACKERS.keys()) or RX["gs_vu"].search(name):
        tags.add("gs_vu1")
    if a in packers_reach:
        tags.add("packet_path")
    if RX["eve"].search(name):
        tags.add("eve")
    if UI_RANGE[0] <= a < UI_RANGE[1] or RX["ui"].search(name):
        tags.add("ui")
    if RX["audio"].search(name):
        tags.add("audio")
    caps = [c for c, lo, hi in CAPS if g and any(lo <= r < hi for r in g["refs"])]
    if caps:
        tags.add("cap")
    return tags, caps


def load_dumps(folder):
    dumps = {}
    for p in sorted(Path(folder).rglob("census_*.txt")):
        meta, counts = {}, {}
        for line in p.read_text().splitlines():
            if line.startswith("#"):
                kv = line[2:].split(" ", 1)
                if len(kv) == 2:
                    meta[kv[0]] = kv[1]
            elif line.strip():
                a, c = line.split()
                counts[int(a, 16)] = int(c)
        meta["vblanks"] = max(1, int(meta.get("measured_vblanks", "1")))
        dumps[meta.get("label", p.stem)] = (meta, counts)
    return dumps


def kv_ints(line):
    return {k: int(v) for k, v in re.findall(r"(\w+)=(-?\d+)", line)}


def summarize_monitors(folder):
    """Per slice/role: EE/GS/audio timing, GPU, HUD flicker, limits, camera, damage; typeperf CPU/GPU."""
    out = {}
    for log in sorted(Path(folder).rglob("game.log")):
        role, label = log.parent.name, log.parent.parent.name
        text = log.read_text(errors="replace")
        m = collections.defaultdict(int)
        # Census window (steady state): ss_* metrics only count [timing] / [hudtrace] lines inside it.
        win = (0, 0)
        for c in log.parent.glob("census_*.txt"):
            hdr = dict(l[2:].split(" ", 1) for l in c.read_text().splitlines() if l.startswith("# ") and " " in l[2:])
            win = (int(hdr.get("start_vb", 0)), int(hdr.get("end_vb", 0)))
        inside = False
        for line in text.splitlines():
            if line.startswith("[timing]"):
                v = kv_ints(line)
                inside = win[0] <= v.get("vblank", -1) <= win[1]
                for k in ("vblank_debt_max_us", "service_gap_max_us", "audio_gap_max_us", "gs_block_max_us"):
                    m[k] = max(m[k], v.get(k, 0))
                    if inside:
                        m["ss_" + k] = max(m["ss_" + k], v.get(k, 0))
                for k in ("catchups", "resyncs", "audio_debt_dropped_samples", "audio_queue_suppressed_samples",
                          "audio_no_device_samples"):
                    m[k] = max(m[k], v.get(k, 0))
            elif "[hudtrace] 1s:" in line:
                v = kv_ints(line)
                for k in ("redraw", "redraw_midframe", "redraw_HUDLESS", "redraw_HUD_PARTIAL", "fresh_HUDLESS",
                          "copy_fallbacks", "history_off_presents", "px_redraw_diff"):
                    m["hud_" + k] += v.get(k, 0)
                    if inside:
                        m["ss_hud_" + k] += v.get(k, 0)
                m["hud_seconds"] += 1
                m["presents_min"] = min(m.get("presents_min", 10**9), v.get("presents", 0))
                if inside:
                    m["ss_presents_min"] = min(m.get("ss_presents_min", 10**9), v.get("presents", 0))
            elif "GPU busy" in line:
                g = re.search(r"GPU busy (\d+)%", line)
                if g:
                    m["gpu_busy_max_pct"] = max(m["gpu_busy_max_pct"], int(g[1]))
            elif "GPU ms per presented frame" in line:
                g = re.search(r"all GS command buffers ([\d.]+)", line)
                if g:
                    m["gpu_ms_max_x100"] = max(m["gpu_ms_max_x100"], int(float(g[1]) * 100))
            elif line.startswith("[limit]"):
                m["limit_lines"] += 1
            elif line.startswith("[camera] view") and "change" in line:
                m["camera_changes"] += 1
            elif line.startswith("[dent]"):
                m["dent_lines"] += 1
            elif line.startswith("[debris]"):
                m["debris_lines"] += 1
            if re.search(r"panic|fatal|assert|VK_ERROR|device lost", line, re.I):
                m["errors"] += 1
        views = sorted(set(re.findall(r"\[camera\] view \d+ \((\w+)\) requested", text)))
        start = re.search(r"\[SESSION\] (?:start|online event \d+): (.*)", text)
        perf = {}
        csv_path = log.parent.parent / "typeperf.csv"
        if csv_path.exists():
            import csv
            rows = list(csv.reader(csv_path.open(errors="replace")))
            if len(rows) > 2:
                head = rows[0]
                def col(pred):
                    idx = [i for i, h in enumerate(head) if pred(h)]
                    vals = []
                    for r in rows[2:]:
                        try:
                            vals.append(sum(float(r[i]) for i in idx if i < len(r) and r[i].strip()))
                        except ValueError:
                            pass
                    return vals
                def stat(vals, f):
                    return round(f(vals), 1) if vals else None
                cpu = col(lambda h: h.endswith(r"(_Total)\% Processor Time"))
                perfp = col(lambda h: h.endswith(r"\% Processor Performance"))
                freq = col(lambda h: h.endswith(r"\Processor Frequency"))
                gpu3d = col(lambda h: "engtype_3D" in h)
                gmem = col(lambda h: "GPU Adapter Memory" in h)
                therm = col(lambda h: "Thermal Zone" in h)
                pcpu = col(lambda h: "Process(eod" in h and "Processor Time" in h)
                perf = dict(cpu_mean=stat(cpu, lambda v: sum(v) / len(v)), cpu_max=stat(cpu, max),
                            perf_pct_min=stat(perfp, min), perf_pct_max=stat(perfp, max),
                            gpu3d_max=stat(gpu3d, max), gpu3d_mean=stat(gpu3d, lambda v: sum(v) / len(v)),
                            gpu_mem_max_mb=stat([x / 2**20 for x in gmem], max), thermal_max_k=stat(therm, max),
                            eod_cpu_max_pct=stat(pcpu, max))
        out[f"{label}/{role}"] = dict(session=start[1] if start else "", views=views, **m, **perf)
    return out


def report(args):
    dumps = load_dumps(args.folder)
    syms, hle, gen = load_symbols(), load_hle(), index_gen()
    mentions, defs, taps = index_src()
    ready = docs_ready()
    # Functions from which a packer is reachable within 2 direct calls.
    reach = set(PACKERS)
    for _ in range(2):
        reach |= {a for a, g in gen.items() if g["calls"] & reach}

    def status(a):
        if a in hle:
            return hle[a][0]
        if a in ready or a in DIFF_IMPL:
            return "decompiled-not-wired"
        return "unhooked"

    def where(a):
        g = gen.get(a)
        locs = []
        if g:
            locs.append(f"{g['file']}:{g['line']}")
        if a in defs:
            locs.append(f"{defs[a][0]}:{defs[a][1]}")
        elif a in mentions:
            locs.append(mentions[a])
        if a in DIFF_IMPL and a not in hle:
            locs.append(DIFF_IMPL[a])
        if a in ready:
            locs.append(ready[a])
        return " ; ".join(locs)

    rows = {}
    for label, (meta, counts) in dumps.items():
        for a, c in counts.items():
            r = rows.setdefault(a, dict(addr=a, modes={}, per_frame={}))
            r["modes"][label] = c
            r["per_frame"][label] = round(c / meta["vblanks"], 2)
    for a, r in rows.items():
        g = gen.get(a)
        tags, caps = classify(a, g, syms, reach)
        r.update(symbol=syms.get(a, ("", ""))[0] or (g or {}).get("name", ""), status=status(a), where=where(a),
                 tags=sorted(tags), caps=caps, native_tap=taps.get(a, False), size=(g or {}).get("n", 0))

    sets = {label: set(c) for label, (m, c) in dumps.items()}
    online = {k for k in sets if k.startswith("online")}
    out = dict(modes={k: dict(functions=len(v), vblanks=dumps[k][0]["vblanks"],
                              hooked=sum(1 for a in v if rows[a]["status"] in ("wrap", "replace", "idle")),
                              by_status=collections.Counter(rows[a]["status"] for a in v),
                              by_tag=collections.Counter(t for a in v for t in rows[a]["tags"]))
                       for k, v in sets.items()})

    def pick(s):
        return sorted(s)

    diffs = {}
    host = lambda k: (k + "_host") if (k + "_host") in sets else next((x for x in sets if x.startswith(k)), None)
    for a_, b_ in (("online_race", "arcade_race"), ("online_battle", "arcade_battle"), ("online_lobby", "main_menu"),
                   ("arcade_race", "main_menu"), ("world_editor", "arcade_race")):
        ka, kb = host(a_), host(b_)
        if ka and kb:
            diffs[f"{ka} \\ {kb}"] = pick(sets[ka] - sets[kb])
    union_online = set().union(*(sets[k] for k in online)) if online else set()
    legacy = {a for a in union_online if {"gs_vu1", "eve", "ui", "packet_path"} & set(rows[a]["tags"])
              and rows[a]["status"] in ("unhooked", "wrap", "decompiled-not-wired")}
    diffs["online ∩ legacy(gs/vu1/eve/ui)"] = pick(legacy)
    all_seen = set(rows)
    caps_static = collections.defaultdict(list)
    for a, g in gen.items():
        if g["orig"]:
            continue
        _, caps = classify(a, g, syms, reach)
        for c in caps:
            caps_static[c].append(a)
    out["caps"] = {c: dict(static=len(v), live=sorted(x for x in v if x in all_seen),
                           cold=sorted(x for x in v if x not in all_seen)) for c, v in caps_static.items()}
    out["double_submission"] = {k: sorted(a for a in v if rows[a]["native_tap"] and rows[a]["status"] == "wrap")
                                for k, v in sets.items()}
    out["packers"] = {k: {f"0x{p:06X}": round(dumps[k][1].get(p, 0) / dumps[k][0]["vblanks"], 1) for p in PACKERS}
                      for k in sets}
    out["diffs"] = diffs
    out["rows"] = {f"0x{a:08X}": r for a, r in rows.items()}
    out["monitors"] = summarize_monitors(args.folder)
    if args.json:
        Path(args.json).write_text(json.dumps(out, indent=1, default=lambda o: sorted(o) if isinstance(o, set) else dict(o)))
    for k, v in out["modes"].items():
        print(f"{k:28s} functions {v['functions']:5d} hooked {v['hooked']:4d} vblanks {v['vblanks']} "
              f"{dict(v['by_status'])} {dict(v['by_tag'])}")
    for k, v in diffs.items():
        print(f"{k}: {len(v)}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("--exe", type=Path, default=REPO / "build/eod.exe")
    r.add_argument("--disc", type=Path, default=Path(os.environ.get("LOCALAPPDATA", "")) / "TDEODRecomp/disc")
    r.add_argument("--card", type=Path, default=None, help="memory card folder copied into career runs")
    r.add_argument("--out", type=Path, required=True)
    r.add_argument("--only", default="")
    r.add_argument("--timeout", type=int, default=600)
    p = sub.add_parser("report")
    p.add_argument("folder", type=Path)
    p.add_argument("--json", default="")
    a = ap.parse_args()
    a.exe = a.exe.resolve() if a.cmd == "run" else None
    run(a) if a.cmd == "run" else report(a)


if __name__ == "__main__":
    main()
