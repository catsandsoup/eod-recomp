#!/usr/bin/env python3
"""Fast decompilation scaffold & dossier generator for EOD-Recomp.

Given hex addresses (or --range LO:HI), extracts in ~1 second:
  - Exact generated recompiled C body from gen/rec_*.c
  - Existing PS2 Ghidra C output from D:/tools/ghidra_out/<ADDR>.c (if present)
  - Paired Xbox Ghidra C output, metadata, calls, strings & xrefs from D:/eod-xbox/ghidra_out
  - Cross-referenced Xbox/PS2 archive inventory (inventory.json) & texture compare (compare/manifest.json)
  - Direct callees (f_XXXXXXXX) & symbols from config/symbols.txt / config/hle.txt
  - Optional ready-to-edit C++ skeleton with Frame RAII, EE helpers, and diff_run hooks.

Usage:
  python tools/decomp_scaffold.py 001779C0 00177B40 00178258 --dump d:/eod-build/t10_dossier.txt
  python tools/decomp_scaffold.py 00214B68 --dump d:/eod-build/world_dossier.txt
  python tools/decomp_scaffold.py 00214B68 --xbox-addr 000A8390 --dump d:/eod-build/world_dossier.txt
  python tools/decomp_scaffold.py --range 00177900:00178400 --list
  python tools/decomp_scaffold.py 001779C0 00177B40 --skeleton src/decomp_mmo_sim.cpp
"""
from __future__ import annotations

import argparse
import csv
import json
import os
import re
from dataclasses import dataclass, field
from pathlib import Path
from typing import Iterable

ROOT = Path(__file__).resolve().parent.parent
GEN_DIR = ROOT / "gen"
SYM_FILE = ROOT / "config" / "symbols.txt"
HLE_FILE = ROOT / "config" / "hle.txt"


def _default_external_path(env_var: str, windows_default: str) -> Path | None:
    env = os.environ.get(env_var, "").strip()
    if env:
        return Path(env)
    if os.name == "nt":
        return Path(windows_default)
    return None


GHIDRA_OUT: Path | None = _default_external_path("EOD_GHIDRA_OUT", "D:/tools/ghidra_out")
XBOX_ROOT: Path | None = _default_external_path("EOD_XBOX_ROOT", "D:/eod-xbox")
XBOX_GHIDRA_OUT: Path | None = _default_external_path(
    "EOD_XBOX_GHIDRA_OUT",
    str(XBOX_ROOT / "ghidra_out") if XBOX_ROOT is not None else "",
)

_ADDR_RE = re.compile(r"^(?:FUN_|f_|0x)?([0-9A-Fa-f]{1,8})$", re.IGNORECASE)


def normalize_addr(raw: str) -> str:
    """Normalize a hex address (e.g. '0x214b68', 'FUN_000a8390', '001779C0') to 8 uppercase hex chars."""
    s = raw.strip()
    m = _ADDR_RE.match(s)
    if not m:
        raise ValueError(f"Invalid hex address: {raw!r}")
    return m.group(1).upper().zfill(8)


def find_file_case_insensitive(directory: Path | None, filename: str) -> Path | None:
    """Locate filename inside directory safely on both case-sensitive and case-insensitive filesystems."""
    if directory is None or not directory.is_dir():
        return None
    direct = directory / filename
    if direct.is_file():
        return direct
    target = filename.lower()
    try:
        for entry in directory.iterdir():
            if entry.is_file() and entry.name.lower() == target:
                return entry
    except OSError:
        return None
    return None


@dataclass
class XboxFuncInfo:
    addr: str
    size: int = 0
    name: str = ""
    namespace: str = ""
    source: str = ""


@dataclass
class XboxMapping:
    xbox_addr: str
    source: str


@dataclass
class XboxContext:
    root: Path | None = None
    ghidra_out: Path | None = None
    functions: dict[str, XboxFuncInfo] = field(default_factory=dict)
    name_to_addr: dict[str, str] = field(default_factory=dict)
    callees: dict[str, list[tuple[str, str]]] = field(default_factory=dict)
    callers: dict[str, list[tuple[str, str]]] = field(default_factory=dict)
    strings: dict[str, list[tuple[str, str]]] = field(default_factory=dict)
    xrefs: dict[str, list[tuple[str, str]]] = field(default_factory=dict)
    inventory_archives: dict[str, dict[str, int]] = field(default_factory=dict)
    inventory_assets: dict[str, list[dict[str, object]]] = field(default_factory=dict)
    compare_textures: dict[str, list[dict[str, object]]] = field(default_factory=dict)

    @property
    def available(self) -> bool:
        return (self.ghidra_out is not None and self.ghidra_out.is_dir()) or (
            self.root is not None and self.root.is_dir()
        )

    def find_c_file(self, xbox_addr: str) -> Path | None:
        if self.ghidra_out is None or not self.ghidra_out.is_dir():
            return None
        addr = normalize_addr(xbox_addr)
        candidates = (
            (self.ghidra_out / "decomp", f"{addr}.c"),
            (self.ghidra_out, f"{addr}.c"),
            (self.ghidra_out / "decomp", f"FUN_{addr.lower()}.c"),
            (self.ghidra_out, f"FUN_{addr.lower()}.c"),
        )
        for directory, fname in candidates:
            hit = find_file_case_insensitive(directory, fname)
            if hit is not None:
                return hit
        return None

    def find_asm_file(self, xbox_addr: str) -> Path | None:
        if self.ghidra_out is None or not self.ghidra_out.is_dir():
            return None
        addr = normalize_addr(xbox_addr)
        for directory in (self.ghidra_out / "decomp", self.ghidra_out):
            hit = find_file_case_insensitive(directory, f"{addr}.asm")
            if hit is not None:
                return hit
        return None


def load_symbols(sym_file: Path = SYM_FILE) -> dict[str, str]:
    syms: dict[str, str] = {}
    if sym_file.exists():
        for line in sym_file.read_text(encoding="utf-8", errors="replace").splitlines():
            m = re.match(r"^\s*([0-9A-Fa-f]{8})\s+(\S+)", line)
            if m:
                syms[m.group(1).upper()] = m.group(2)
    return syms


def load_hle(hle_file: Path = HLE_FILE) -> dict[str, str]:
    hle: dict[str, str] = {}
    if hle_file.exists():
        for line in hle_file.read_text(encoding="utf-8", errors="replace").splitlines():
            m = re.match(r"^\s*([0-9A-Fa-f]{8})\s+(.*)", line)
            if m:
                hle[m.group(1).upper()] = m.group(2).strip()
    return hle


def load_table_addrs(gen_dir: Path = GEN_DIR) -> list[int]:
    t = gen_dir / "table.c"
    if not t.exists():
        return []
    return sorted(
        {
            int(m.group(1), 16)
            for m in re.finditer(
                r"0x([0-9A-Fa-f]{8}),\s*f_",
                t.read_text(encoding="utf-8", errors="replace"),
            )
        }
    )


def extract_rec_bodies(target_addrs: set[str], gen_dir: Path = GEN_DIR) -> dict[str, tuple[str, str]]:
    """Return {ADDR8: (rec_filename, function_body_text)}."""
    found: dict[str, tuple[str, str]] = {}
    remaining = set(target_addrs)
    if not remaining or not gen_dir.is_dir():
        return found
    header_pat = re.compile(r"^void\s+f_([0-9A-Fa-f]{8})(?:_orig)?\s*\(\s*void\s*\)\s*\{")
    for rec in sorted(gen_dir.glob("rec_*.c")):
        if not remaining:
            break
        lines = rec.read_text(encoding="utf-8", errors="replace").splitlines()
        i = 0
        n = len(lines)
        while i < n and remaining:
            m = header_pat.match(lines[i])
            if m:
                addr = m.group(1).upper()
                if addr in remaining:
                    body = [lines[i]]
                    depth = lines[i].count("{") - lines[i].count("}")
                    i += 1
                    while i < n and depth > 0:
                        body.append(lines[i])
                        depth += lines[i].count("{") - lines[i].count("}")
                        i += 1
                    found[addr] = (rec.name, "\n".join(body))
                    remaining.remove(addr)
                    continue
            i += 1
    return found


def find_callees(body: str, self_addr: str) -> list[str]:
    callees = sorted({m.group(1).upper() for m in re.finditer(r"\bf_([0-9A-Fa-f]{8})\b", body)})
    return [c for c in callees if c != self_addr]


def load_xbox_context(
    xbox_root: Path | None = None,
    xbox_ghidra_out: Path | None = None,
) -> XboxContext:
    """Load Xbox Ghidra metadata TSVs, inventory.json, and compare/manifest.json if present."""
    if xbox_ghidra_out is None and xbox_root is not None:
        xbox_ghidra_out = xbox_root / "ghidra_out"
    ctx = XboxContext(root=xbox_root, ghidra_out=xbox_ghidra_out)

    if xbox_ghidra_out is not None and xbox_ghidra_out.is_dir():
        funcs_tsv = xbox_ghidra_out / "functions.tsv"
        if funcs_tsv.is_file():
            for line in funcs_tsv.read_text(encoding="utf-8", errors="replace").splitlines()[1:]:
                parts = line.split("\t")
                if len(parts) < 3:
                    continue
                try:
                    addr = normalize_addr(parts[0])
                except ValueError:
                    continue
                size = int(parts[1]) if parts[1].isdigit() else 0
                name = parts[2].strip()
                namespace = parts[3].strip() if len(parts) > 3 else ""
                source = parts[4].strip() if len(parts) > 4 else ""
                ctx.functions[addr] = XboxFuncInfo(
                    addr=addr, size=size, name=name, namespace=namespace, source=source
                )
                if name and not name.startswith(("FUN_", "caseD_", "switchD_")):
                    ctx.name_to_addr.setdefault(name, addr)

        calls_tsv = xbox_ghidra_out / "calls.tsv"
        if calls_tsv.is_file():
            for line in calls_tsv.read_text(encoding="utf-8", errors="replace").splitlines()[1:]:
                parts = line.split("\t")
                if len(parts) < 4:
                    continue
                try:
                    caller_a = normalize_addr(parts[0])
                    callee_a = normalize_addr(parts[2])
                except ValueError:
                    continue
                caller_n = parts[1].strip()
                callee_n = parts[3].strip()
                ctx.callees.setdefault(caller_a, []).append((callee_a, callee_n))
                ctx.callers.setdefault(callee_a, []).append((caller_a, caller_n))

        strings_tsv = xbox_ghidra_out / "strings_by_func.tsv"
        if strings_tsv.is_file():
            for line in strings_tsv.read_text(encoding="utf-8", errors="replace").splitlines()[1:]:
                parts = line.split("\t")
                if len(parts) < 4:
                    continue
                try:
                    func_a = normalize_addr(parts[0])
                except ValueError:
                    continue
                str_a = parts[2].strip().upper()
                text = parts[3].strip()
                ctx.strings.setdefault(func_a, []).append((str_a, text))

        xrefs_tsv = xbox_ghidra_out / "xrefs.tsv"
        if xrefs_tsv.is_file():
            for line in xrefs_tsv.read_text(encoding="utf-8", errors="replace").splitlines():
                parts = line.split("\t")
                if len(parts) < 3:
                    continue
                try:
                    target_a = normalize_addr(parts[0])
                    from_a = normalize_addr(parts[1])
                except ValueError:
                    continue
                ref_type = parts[2].strip()
                ctx.xrefs.setdefault(target_a, []).append((from_a, ref_type))

    if xbox_root is not None and xbox_root.is_dir():
        inv_path = xbox_root / "inventory.json"
        if inv_path.is_file():
            try:
                inv = json.loads(inv_path.read_text(encoding="utf-8", errors="replace"))
            except (OSError, json.JSONDecodeError):
                inv = {}
            if isinstance(inv, dict):
                for platform in ("xbox", "ps2"):
                    pdata = inv.get(platform)
                    if not isinstance(pdata, dict):
                        continue
                    for archive, val in pdata.items():
                        if not isinstance(val, list) or len(val) < 2 or not isinstance(val[1], list):
                            continue
                        entries = val[1]
                        ctx.inventory_archives.setdefault(archive.lower(), {})[platform] = len(entries)
                        for item in entries:
                            if not isinstance(item, list) or len(item) < 4:
                                continue
                            asset_name = str(item[0])
                            ctx.inventory_assets.setdefault(asset_name.lower(), []).append(
                                {
                                    "platform": platform,
                                    "archive": archive,
                                    "name": asset_name,
                                    "fourcc": str(item[1]).strip(),
                                    "size": int(item[3]) if isinstance(item[3], int) else item[3],
                                }
                            )

        compare_manifest = xbox_root / "compare" / "manifest.json"
        if compare_manifest.is_file():
            try:
                manifest = json.loads(compare_manifest.read_text(encoding="utf-8", errors="replace"))
            except (OSError, json.JSONDecodeError):
                manifest = []
            if isinstance(manifest, list):
                for rec in manifest:
                    if not isinstance(rec, dict):
                        continue
                    tex = str(rec.get("texture", "")).strip()
                    ps2_src = str(rec.get("ps2_source", "")).strip()
                    if tex:
                        ctx.compare_textures.setdefault(tex.lower(), []).append(rec)
                    if ps2_src and ps2_src.lower() != tex.lower():
                        ctx.compare_textures.setdefault(ps2_src.lower(), []).append(rec)

    return ctx


def load_map_file(path: Path) -> dict[str, XboxMapping]:
    """Load PS2->Xbox address pairs from a JSON, TSV, CSV, or whitespace-delimited map file."""
    mapping: dict[str, XboxMapping] = {}
    if not path.is_file():
        return mapping
    src = path.name
    suffix = path.suffix.lower()

    if suffix == ".json":
        try:
            data = json.loads(path.read_text(encoding="utf-8", errors="replace"))
        except (OSError, json.JSONDecodeError):
            return mapping
        if isinstance(data, dict):
            # Support {"00214B68": "000A8390"} or {"mappings": [...]}
            items = data.get("mappings") if isinstance(data.get("mappings"), list) else None
            if items is not None:
                data = items
            else:
                for k, v in data.items():
                    xb_raw = v.get("xbox") or v.get("xbox_addr") if isinstance(v, dict) else v
                    if not isinstance(xb_raw, str):
                        continue
                    try:
                        mapping[normalize_addr(k)] = XboxMapping(normalize_addr(xb_raw), src)
                    except ValueError:
                        continue
                return mapping
        if isinstance(data, list):
            for rec in data:
                if not isinstance(rec, dict):
                    continue
                ps2_raw = rec.get("ps2") or rec.get("ps2_addr") or rec.get("ps2Addr")
                xb_raw = rec.get("xbox") or rec.get("xbox_addr") or rec.get("xboxAddr")
                if isinstance(ps2_raw, str) and isinstance(xb_raw, str):
                    try:
                        mapping[normalize_addr(ps2_raw)] = XboxMapping(normalize_addr(xb_raw), src)
                    except ValueError:
                        continue
        return mapping

    # TSV / CSV / plain text
    text = path.read_text(encoding="utf-8", errors="replace")
    if suffix == ".csv":
        rows: Iterable[list[str]] = csv.reader(text.splitlines())
    else:
        rows = (re.split(r"[\t,\s]+", line.strip()) for line in text.splitlines())
    for cols in rows:
        if not cols or cols[0].startswith("#") or len(cols) < 2:
            continue
        try:
            ps2_a = normalize_addr(cols[0])
            xb_a = normalize_addr(cols[1])
        except ValueError:
            continue
        mapping[ps2_a] = XboxMapping(xb_a, src)
    return mapping


def load_doc_xbox_mappings(root: Path = ROOT) -> dict[str, XboxMapping]:
    """Extract verified PS2<->Xbox function address pairs from repo docs and source headers."""
    mapping: dict[str, XboxMapping] = {}
    native_doc = root / "docs" / "NATIVE_RENDERER.md"
    if native_doc.is_file():
        text = native_doc.read_text(encoding="utf-8", errors="replace")
        # Inline pairs like: `FUN_000a8390` = `0x214B68`
        for m in re.finditer(r"`FUN_([0-9A-Fa-f]{6,8})`\s*=\s*`0x([0-9A-Fa-f]{6,8})`", text):
            xb = normalize_addr(m.group(1))
            ps2 = normalize_addr(m.group(2))
            mapping[ps2] = XboxMapping(xb, "docs/NATIVE_RENDERER.md")
        # Markdown table rows: | `0x214B68` | Name | `0x0A8390` | ...
        for m in re.finditer(
            r"^\|\s*`0x([0-9A-Fa-f]{6,8})`\s*\|[^|]*\|\s*`0x([0-9A-Fa-f]{6,8})`\s*\|",
            text,
            re.MULTILINE,
        ):
            ps2 = normalize_addr(m.group(1))
            xb = normalize_addr(m.group(2))
            mapping[ps2] = XboxMapping(xb, "docs/NATIVE_RENDERER.md")

    # Structured docstrings in src/: @addr_ps2 0x... / @addr_xbox 0x...
    src_dir = root / "src"
    if src_dir.is_dir():
        pair_pat = re.compile(
            r"@addr_ps2\s+(?:0x)?([0-9A-Fa-f]{6,8}).{0,200}?@addr_xbox\s+(?:0x)?([0-9A-Fa-f]{6,8})",
            re.DOTALL,
        )
        for cpp in sorted(src_dir.glob("*.cpp")):
            try:
                content = cpp.read_text(encoding="utf-8", errors="replace")
            except OSError:
                continue
            if "@addr_xbox" not in content:
                continue
            for m in pair_pat.finditer(content):
                ps2 = normalize_addr(m.group(1))
                xb = normalize_addr(m.group(2))
                mapping[ps2] = XboxMapping(xb, f"src/{cpp.name}")
    return mapping


def build_xbox_address_map(
    syms: dict[str, str],
    xbox_ctx: XboxContext,
    root: Path = ROOT,
    explicit_map_path: Path | None = None,
) -> dict[str, XboxMapping]:
    """Assemble PS2->Xbox address mappings from docs, symbol names, auto-discovered maps, and explicit map."""
    mapping: dict[str, XboxMapping] = {}

    # 1. Exact symbol name match between PS2 symbols.txt and Xbox functions.tsv
    if xbox_ctx.name_to_addr:
        for ps2_addr, sym in syms.items():
            xb_addr = xbox_ctx.name_to_addr.get(sym)
            if xb_addr:
                mapping[ps2_addr] = XboxMapping(xb_addr, "symbol-match")

    # 2. Verified mappings in repo docs / src headers
    mapping.update(load_doc_xbox_mappings(root))

    # 3. Auto-discovered map files in repo config/ and Xbox directories
    candidate_maps: list[Path] = [
        root / "config" / "xbox_map.json",
        root / "config" / "xbox_map.tsv",
        root / "config" / "xbox_map.csv",
        root / "config" / "ps2_xbox_map.json",
        root / "config" / "ps2_xbox_map.tsv",
    ]
    if xbox_ctx.root is not None:
        candidate_maps.extend(
            [
                xbox_ctx.root / "ps2_xbox_map.json",
                xbox_ctx.root / "ps2_xbox_map.tsv",
                xbox_ctx.root / "ps2_xbox_map.csv",
            ]
        )
        compare_dir = xbox_ctx.root / "compare"
        if compare_dir.is_dir():
            for pat in ("*map*.json", "*map*.tsv", "*map*.csv"):
                candidate_maps.extend(sorted(compare_dir.glob(pat)))
    if xbox_ctx.ghidra_out is not None:
        candidate_maps.extend(
            [
                xbox_ctx.ghidra_out / "ps2_xbox_map.json",
                xbox_ctx.ghidra_out / "ps2_xbox_map.tsv",
            ]
        )

    for p in candidate_maps:
        if p.is_file():
            mapping.update(load_map_file(p))

    # 4. Explicit --xbox-map overrides auto-discovered files
    if explicit_map_path is not None:
        mapping.update(load_map_file(explicit_map_path))

    return mapping


def parse_cli_xbox_addrs(
    raw_items: list[str] | None,
    ps2_addrs: list[str],
) -> tuple[dict[str, XboxMapping], list[str]]:
    """Parse --xbox-addr flags.

    Supports:
      - Explicit pair: PS2=XBOX (e.g. 00214B68=000A8390)
      - Bare address(es): paired positionally with ps2_addrs, or returned as standalone Xbox addrs
        when ps2_addrs is empty.
      - Comma-separated values within a single flag.
    """
    overrides: dict[str, XboxMapping] = {}
    bare: list[str] = []
    for raw in raw_items or []:
        for token in raw.split(","):
            token = token.strip()
            if not token:
                continue
            if "=" in token:
                ps2_part, xb_part = token.split("=", 1)
                overrides[normalize_addr(ps2_part)] = XboxMapping(normalize_addr(xb_part), "--xbox-addr")
            else:
                bare.append(normalize_addr(token))

    standalone: list[str] = []
    if bare:
        if not ps2_addrs:
            standalone = list(dict.fromkeys(bare))
        elif len(bare) == len(ps2_addrs):
            for ps2_a, xb_a in zip(ps2_addrs, bare):
                overrides[ps2_a] = XboxMapping(xb_a, "--xbox-addr")
        elif len(bare) == 1:
            overrides[ps2_addrs[0]] = XboxMapping(bare[0], "--xbox-addr")
        else:
            raise ValueError(
                f"Got {len(bare)} bare --xbox-addr values for {len(ps2_addrs)} PS2 addresses; "
                "pass 1 value, match the PS2 address count, or use PS2=XBOX pairs."
            )
    return overrides, standalone


def find_xbox_asset_xrefs(
    xbox_addr: str,
    xbox_ctx: XboxContext,
    extra_text: str = "",
) -> tuple[list[str], list[str]]:
    """Cross-reference strings from an Xbox function (and optional C text) against inventory.json and compare/manifest.json."""
    tokens: list[str] = []
    seen: set[str] = set()

    for _, s in xbox_ctx.strings.get(xbox_addr, []):
        key = s.strip().lower()
        if key and key not in seen:
            seen.add(key)
            tokens.append(s.strip())

    if extra_text:
        for m in re.finditer(r'"([A-Za-z0-9_.-]+\.[A-Za-z0-9_]{2,4})"', extra_text):
            key = m.group(1).lower()
            if key not in seen:
                seen.add(key)
                tokens.append(m.group(1))

    inv_lines: list[str] = []
    cmp_lines: list[str] = []
    seen_cmp: set[tuple[str, str]] = set()

    for tok in tokens:
        low = tok.lower()
        if low in xbox_ctx.inventory_archives:
            counts = xbox_ctx.inventory_archives[low]
            inv_lines.append(
                f"archive {tok}: ps2={counts.get('ps2', 0)} entries, xbox={counts.get('xbox', 0)} entries"
            )
        elif low in xbox_ctx.inventory_assets:
            hits = xbox_ctx.inventory_assets[low]
            by_plat: dict[str, list[dict[str, object]]] = {}
            for h in hits:
                by_plat.setdefault(str(h["platform"]), []).append(h)
            summary_parts = []
            for plat in ("ps2", "xbox"):
                if plat in by_plat:
                    sample = by_plat[plat][0]
                    summary_parts.append(
                        f"{plat}={sample['fourcc']}/{sample['size']}B ({len(by_plat[plat])}x, e.g. {sample['archive']})"
                    )
            inv_lines.append(f"asset {tok}: {', '.join(summary_parts)}")

        if low in xbox_ctx.compare_textures:
            for rec in xbox_ctx.compare_textures[low]:
                pair_key = (str(rec.get("archive", "")), str(rec.get("texture", "")))
                if pair_key in seen_cmp:
                    continue
                seen_cmp.add(pair_key)
                cmp_lines.append(
                    f"compare {rec.get('archive')}/{rec.get('texture')} ({rec.get('category', '')}): "
                    f"ps2={rec.get('ps2_source')} {rec.get('ps2_bits')}bpp {rec.get('ps2_size')} vs "
                    f"xbox={rec.get('xbox_format')} {rec.get('xbox_size')}"
                )

    return inv_lines, cmp_lines


def format_xbox_section(xbox_addr: str, xbox_ctx: XboxContext, map_source: str = "") -> str:
    """Format Xbox Ghidra metadata, C output, calls, strings, xrefs, and inventory/compare hits."""
    addr = normalize_addr(xbox_addr)
    info = xbox_ctx.functions.get(addr)
    name = info.name if info else f"FUN_{addr.lower()}"
    size_str = f"{info.size}B" if info and info.size else "unknown size"
    src_note = f", mapped via {map_source}" if map_source else ""

    lines = [f"--- Xbox Ghidra 0x{addr} ({name}, {size_str}{src_note}) ---"]

    if not xbox_ctx.available:
        lines.append("(Xbox data directory not present on this machine — graceful fallback)")
        return "\n".join(lines) + "\n"

    xb_callees = xbox_ctx.callees.get(addr, [])
    if xb_callees:
        uniq = list(dict.fromkeys(xb_callees))
        lines.append(
            f"Xbox Callees ({len(uniq)}): "
            + ", ".join(f"0x{a} ({n})" for a, n in uniq[:30])
            + (" ..." if len(uniq) > 30 else "")
        )

    xb_callers = xbox_ctx.callers.get(addr, [])
    if xb_callers:
        uniq = list(dict.fromkeys(xb_callers))
        lines.append(
            f"Xbox Callers ({len(uniq)}): "
            + ", ".join(f"0x{a} ({n})" for a, n in uniq[:20])
            + (" ..." if len(uniq) > 20 else "")
        )

    xb_strings = xbox_ctx.strings.get(addr, [])
    if xb_strings:
        lines.append(f"Xbox Strings ({len(xb_strings)}):")
        for str_a, text in xb_strings[:25]:
            lines.append(f"  0x{str_a}: {text!r}")
        if len(xb_strings) > 25:
            lines.append(f"  ... ({len(xb_strings) - 25} more)")

    xb_xrefs = xbox_ctx.xrefs.get(addr, [])
    if xb_xrefs:
        lines.append(
            f"Xbox Xrefs ({len(xb_xrefs)}): "
            + ", ".join(f"0x{fa} ({rt})" for fa, rt in xb_xrefs[:20])
        )

    c_path = xbox_ctx.find_c_file(addr)
    c_text = ""
    if c_path is not None:
        c_text = c_path.read_text(encoding="utf-8", errors="replace")
        lines.append(f"--- Xbox Ghidra C ({c_path}) ---")
        lines.append(c_text.rstrip())
    else:
        asm_path = xbox_ctx.find_asm_file(addr)
        if asm_path is not None:
            lines.append(f"(Xbox Ghidra C not exported; asm available at {asm_path})")
        else:
            lines.append("(Xbox Ghidra C not yet exported in ghidra_out/decomp/)")

    inv_lines, cmp_lines = find_xbox_asset_xrefs(addr, xbox_ctx, extra_text=c_text)
    if inv_lines:
        lines.append(f"--- Xbox/PS2 Inventory Xrefs ({len(inv_lines)}) ---")
        lines.extend(f"  {entry}" for entry in inv_lines[:20])
    if cmp_lines:
        lines.append(f"--- Xbox/PS2 Compare Manifest ({len(cmp_lines)}) ---")
        lines.extend(f"  {entry}" for entry in cmp_lines[:20])

    return "\n".join(lines) + "\n"


def xbox_list_status(xbox_addr: str | None, xbox_ctx: XboxContext) -> str:
    if not xbox_addr:
        return "-"
    if xbox_ctx.find_c_file(xbox_addr) is not None:
        return f"0x{xbox_addr}(c)"
    if xbox_addr in xbox_ctx.functions:
        return f"0x{xbox_addr}(tsv)"
    return f"0x{xbox_addr}"


def generate_skeleton(
    addrs: list[str],
    bodies: dict[str, tuple[str, str]],
    syms: dict[str, str],
    out_cpp: Path,
    xbox_map: dict[str, XboxMapping] | None = None,
) -> None:
    xbox_map = xbox_map or {}
    all_callees: set[str] = set()
    for a in addrs:
        if a in bodies:
            all_callees.update(find_callees(bodies[a][1], a))
    extern_decls = "\n".join(f"void f_{c}(void);" for c in sorted(all_callees))
    orig_decls = "\n".join(f"void f_{a}_orig(void);" for a in addrs)

    fn_stubs = []
    diff_wrappers = []
    for a in addrs:
        sym = syms.get(a, f"func_{a.lower()}")
        xb = xbox_map.get(a)
        xb_comment = f" | @addr_xbox 0x{xb.xbox_addr}" if xb else ""
        fn_stubs.append(
            f"""// ---- @addr_ps2 0x{a}{xb_comment} {sym} ----
void decomp_{a.lower()}() {{
    Frame frame;
    // TODO: implement bit-exact C++ for 0x{a} ({sym})
    f_{a}_orig();
}}
"""
        )
        diff_wrappers.append(
            f'extern "C" void f_{a}(void) {{ diff_run(0x{a}u, decomp_{a.lower()}, f_{a}_orig); }}'
        )

    cpp = f"""// Auto-scaffolded by tools/decomp_scaffold.py — replace TODO bodies with clean, bit-exact C++.
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/memory.h"

#include <cstdint>
#include <cstring>

extern "C" {{
{extern_decls}
{orig_decls}
}}

namespace {{

inline uint32_t reg(int r) {{ return g_ee.r[r].uw[0]; }}
inline int32_t sreg(int r) {{ return g_ee.r[r].sw[0]; }}
inline void set(int r, int32_t v) {{ g_ee.r[r].sd[0] = v; }}
inline void setu(int r, uint32_t v) {{ g_ee.r[r].sd[0] = (int32_t)v; }}
inline uint32_t lwu(uint32_t a) {{ return MEM_LW(a); }}
inline int32_t lw(uint32_t a) {{ return (int32_t)MEM_LW(a); }}
inline void sw(uint32_t a, uint32_t v) {{ MEM_SW(a, v); }}
inline float bits_f(uint32_t u) {{ float f; std::memcpy(&f, &u, 4); return f; }}
inline uint32_t f_bits(float f) {{ uint32_t u; std::memcpy(&u, &f, 4); return u; }}
inline float rf(uint32_t a) {{ return bits_f(MEM_LW(a)); }}
inline void sf(uint32_t a, float f) {{ MEM_SW(a, f_bits(f)); }}
inline void call_fn(void (*fn)(void), uint32_t ra) {{ set(31, (int32_t)ra); fn(); }}

struct Frame {{
    uint64_t saved_sp;
    uint64_t saved_ra;
    Frame() : saved_sp(g_ee.r[29].ud[0]), saved_ra(g_ee.r[31].ud[0]) {{}}
    ~Frame() {{ g_ee.r[29].ud[0] = saved_sp; g_ee.r[31].ud[0] = saved_ra; }}
}};

{chr(10).join(fn_stubs)}
}}  // namespace

{chr(10).join(diff_wrappers)}
"""
    out_cpp.write_text(cpp, encoding="utf-8")
    print(f"Wrote skeleton: {out_cpp} ({len(addrs)} functions)")


def main(argv: list[str] | None = None) -> None:
    ap = argparse.ArgumentParser(description="EOD-Recomp decompilation dossier & skeleton generator")
    ap.add_argument("addrs", nargs="*", help="PS2 hex addresses (e.g. 001779C0 0x177B40)")
    ap.add_argument("--range", dest="addr_range", help="Inclusive PS2 hex range LO:HI from gen/table.c")
    ap.add_argument("--list", action="store_true", help="List functions in range with line counts & HLE/Xbox status")
    ap.add_argument("--dump", type=Path, help="Write full dossier (recomp C + PS2/Xbox Ghidra C + callees) to file")
    ap.add_argument("--skeleton", type=Path, help="Generate ready-to-edit C++ skeleton file")
    ap.add_argument(
        "--xbox-addr",
        action="append",
        dest="xbox_addrs",
        help="Xbox hex address (e.g. 000A8390) or PS2=XBOX pair (e.g. 00214B68=000A8390); repeatable",
    )
    ap.add_argument("--xbox-root", type=Path, default=XBOX_ROOT, help="Path to eod-xbox directory (default: D:/eod-xbox on Windows)")
    ap.add_argument("--xbox-ghidra-out", type=Path, default=None, help="Path to Xbox ghidra_out directory (default: <xbox-root>/ghidra_out)")
    ap.add_argument("--xbox-map", type=Path, default=None, help="Optional PS2->Xbox address map file (.json/.tsv/.csv)")
    ap.add_argument("--ghidra-out", type=Path, default=GHIDRA_OUT, help="Path to PS2 ghidra_out directory (default: D:/tools/ghidra_out on Windows)")
    args = ap.parse_args(argv)

    syms = load_symbols()
    hle = load_hle()

    addrs: list[str] = []
    for raw in args.addrs:
        try:
            addrs.append(normalize_addr(raw))
        except ValueError as exc:
            ap.error(str(exc))

    if args.addr_range:
        try:
            lo_s, hi_s = args.addr_range.split(":")
            lo, hi = int(lo_s, 16), int(hi_s, 16)
        except ValueError:
            ap.error(f"Invalid --range {args.addr_range!r}; expected LO:HI in hex")
        for a in load_table_addrs():
            if lo <= a <= hi:
                addrs.append(f"{a:08X}")

    addrs = list(dict.fromkeys(addrs))

    try:
        cli_xbox_overrides, standalone_xbox = parse_cli_xbox_addrs(args.xbox_addrs, addrs)
    except ValueError as exc:
        ap.error(str(exc))

    if not addrs and not standalone_xbox:
        ap.error("Provide PS2 hex addresses, --range LO:HI, or --xbox-addr")

    xbox_ghidra = args.xbox_ghidra_out
    if xbox_ghidra is None:
        if args.xbox_root is not None:
            xbox_ghidra = args.xbox_root / "ghidra_out"
        else:
            xbox_ghidra = XBOX_GHIDRA_OUT

    xbox_ctx = load_xbox_context(xbox_root=args.xbox_root, xbox_ghidra_out=xbox_ghidra)
    xbox_map = build_xbox_address_map(
        syms=syms,
        xbox_ctx=xbox_ctx,
        root=ROOT,
        explicit_map_path=args.xbox_map,
    )
    xbox_map.update(cli_xbox_overrides)

    bodies = extract_rec_bodies(set(addrs)) if addrs else {}

    if args.list or (not args.dump and not args.skeleton):
        if addrs:
            print(f"{'ADDR':10} {'LINES':6} {'CALLEES':8} {'HLE':6} {'GHIDRA':6} {'XBOX':16} SYMBOL")
            for a in addrs:
                rec_info = bodies.get(a)
                lines_n = len(rec_info[1].splitlines()) if rec_info else 0
                callees = find_callees(rec_info[1], a) if rec_info else []
                has_hle = "yes" if a in hle else "-"
                gh_hit = find_file_case_insensitive(args.ghidra_out, f"{a}.c")
                has_gh = "yes" if gh_hit is not None else "-"
                xb_mapping = xbox_map.get(a)
                xb_status = xbox_list_status(xb_mapping.xbox_addr if xb_mapping else None, xbox_ctx)
                sym = syms.get(a, "")
                print(f"0x{a} {lines_n:6d} {len(callees):8d} {has_hle:6} {has_gh:6} {xb_status:16} {sym}")
        if standalone_xbox:
            print(f"{'XBOX_ADDR':12} {'SIZE':7} {'CALLEES':8} {'STRINGS':8} {'DECOMP':8} NAME")
            for xa in standalone_xbox:
                info = xbox_ctx.functions.get(xa)
                size_n = info.size if info else 0
                name = info.name if info else f"FUN_{xa.lower()}"
                n_callees = len(dict.fromkeys(xbox_ctx.callees.get(xa, [])))
                n_strings = len(xbox_ctx.strings.get(xa, []))
                has_c = "yes" if xbox_ctx.find_c_file(xa) is not None else "-"
                print(f"0x{xa:10} {size_n:7d} {n_callees:8d} {n_strings:8d} {has_c:8} {name}")

    if args.dump:
        parts = []
        for a in addrs:
            sym = syms.get(a, f"f_{a}")
            rec_info = bodies.get(a)
            callees = find_callees(rec_info[1], a) if rec_info else []
            gh_path = find_file_case_insensitive(args.ghidra_out, f"{a}.c")
            xb_mapping = xbox_map.get(a)
            xb_header = (
                f"0x{xb_mapping.xbox_addr} (via {xb_mapping.source})" if xb_mapping else "unmapped"
            )
            parts.append(
                f"{'=' * 80}\n"
                f"FUNCTION 0x{a} ({sym})\n"
                f"HLE: {hle.get(a, 'none')}\n"
                f"Xbox: {xb_header}\n"
                f"Callees ({len(callees)}): {', '.join('0x' + c for c in callees)}\n"
            )
            if rec_info:
                parts.append(f"--- {rec_info[0]} ({len(rec_info[1].splitlines())} lines) ---\n{rec_info[1]}\n")
            else:
                parts.append("--- NOT FOUND IN gen/rec_*.c ---\n")
            if gh_path is not None:
                parts.append(f"--- Ghidra ({gh_path}) ---\n{gh_path.read_text(encoding='utf-8', errors='replace')}\n")
            if xb_mapping is not None:
                parts.append(format_xbox_section(xb_mapping.xbox_addr, xbox_ctx, map_source=xb_mapping.source))

        for xa in standalone_xbox:
            parts.append(f"{'=' * 80}\nXBOX FUNCTION 0x{xa}\n")
            parts.append(format_xbox_section(xa, xbox_ctx, map_source="--xbox-addr"))

        args.dump.parent.mkdir(parents=True, exist_ok=True)
        args.dump.write_text("\n".join(parts), encoding="utf-8")
        total = len(addrs) + len(standalone_xbox)
        print(f"Wrote dossier: {args.dump} ({total} functions)")

    if args.skeleton:
        if not addrs:
            ap.error("--skeleton requires at least one PS2 address")
        args.skeleton.parent.mkdir(parents=True, exist_ok=True)
        generate_skeleton(addrs, bodies, syms, args.skeleton, xbox_map=xbox_map)


if __name__ == "__main__":
    main()
