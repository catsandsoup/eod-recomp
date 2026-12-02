#!/usr/bin/env python3
"""Unit and CLI tests for tools/decomp_scaffold.py (PS2 + Xbox Ghidra & cross-ref integration)."""
from __future__ import annotations

import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
TOOLS_DIR = ROOT / "tools"
SCRIPT_PATH = TOOLS_DIR / "decomp_scaffold.py"
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

import decomp_scaffold as ds  # noqa: E402


def _make_xbox_fixture(base: Path) -> Path:
    """Create a synthetic cross-platform eod-xbox directory tree for testing."""
    xbox_root = base / "eod-xbox"
    gh_out = xbox_root / "ghidra_out"
    decomp_dir = gh_out / "decomp"
    compare_dir = xbox_root / "compare"
    decomp_dir.mkdir(parents=True)
    compare_dir.mkdir(parents=True)

    (gh_out / "functions.tsv").write_text(
        "addr\tsize\tname\tnamespace\tsource\n"
        "000982B0\t914\tFUN_000982b0\tGlobal\tDEFAULT\n"
        "000A8390\t512\tWorldFrameRender\tGlobal\tUSER_DEFINED\n"
        "00011100\t1025\tFUN_00011100\tGlobal\tDEFAULT\n",
        encoding="utf-8",
    )
    (gh_out / "calls.tsv").write_text(
        "callerAddr\tcallerName\tcalleeAddr\tcalleeName\n"
        "000982B0\tFUN_000982b0\t001C9A50\tD3D8LTCG::D3DDevice_SetStreamSource_4\n"
        "000A8390\tWorldFrameRender\t000982B0\tFUN_000982b0\n",
        encoding="utf-8",
    )
    (gh_out / "strings_by_func.tsv").write_text(
        "funcAddr\tfuncName\tstrAddr\tstring\n"
        "000982B0\tFUN_000982b0\t001E3604\tafton.trk\n"
        "000982B0\tFUN_000982b0\t001E3620\trd-alp.tex\n",
        encoding="utf-8",
    )
    (gh_out / "xrefs.tsv").write_text(
        "000982B0\t000A83A4\tUNCONDITIONAL_CALL\t-\n",
        encoding="utf-8",
    )
    (decomp_dir / "000982B0.c").write_text(
        '// FUN_000982b0 @ 000982b0 (size 914)\n'
        'void FUN_000982b0(int param_1) {\n'
        '  /* uses "rd-alp.tex" */\n'
        '}\n',
        encoding="utf-8",
    )
    (xbox_root / "inventory.json").write_text(
        json.dumps(
            {
                "xbox": {
                    "afton.trk": [
                        7,
                        [["rd-alp.tex", "TEX ", 10, 43808]],
                    ]
                },
                "ps2": {
                    "afton.trk": [
                        6,
                        [["rd-alp.tex", "TEX ", 10, 12290]],
                    ]
                },
            }
        ),
        encoding="utf-8",
    )
    (compare_dir / "manifest.json").write_text(
        json.dumps(
            [
                {
                    "archive": "afton.trk",
                    "texture": "rd-alp.tex",
                    "category": "track ground",
                    "ps2_source": "rd-alp.tm0",
                    "ps2_bits": 4,
                    "ps2_size": [256, 256],
                    "xbox_format": "DXT3",
                    "xbox_size": [256, 256],
                }
            ]
        ),
        encoding="utf-8",
    )
    (compare_dir / "ps2_xbox_map.json").write_text(
        json.dumps({"001779C0": "000982B0"}),
        encoding="utf-8",
    )
    return xbox_root


class TestDecompScaffoldXbox(unittest.TestCase):
    def test_normalize_addr(self) -> None:
        self.assertEqual(ds.normalize_addr("0x214b68"), "00214B68")
        self.assertEqual(ds.normalize_addr("FUN_000a8390"), "000A8390")
        self.assertEqual(ds.normalize_addr("f_001779c0"), "001779C0")
        self.assertEqual(ds.normalize_addr("982b0"), "000982B0")
        with self.assertRaises(ValueError):
            ds.normalize_addr("not_hex")

    def test_load_xbox_context_and_format_mapped(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            xbox_root = _make_xbox_fixture(Path(td))
            ctx = ds.load_xbox_context(xbox_root=xbox_root)
            self.assertTrue(ctx.available)
            self.assertIn("000982B0", ctx.functions)
            self.assertEqual(ctx.functions["000982B0"].size, 914)
            self.assertIsNotNone(ctx.find_c_file("000982B0"))

            section = ds.format_xbox_section("000982B0", ctx, map_source="ps2_xbox_map.json")
            self.assertIn("Xbox Ghidra 0x000982B0", section)
            self.assertIn("D3D8LTCG::D3DDevice_SetStreamSource_4", section)
            self.assertIn("Xbox Callers (1): 0x000A8390 (WorldFrameRender)", section)
            self.assertIn("0x001E3604: 'afton.trk'", section)
            self.assertIn("Xbox Xrefs (1): 0x000A83A4 (UNCONDITIONAL_CALL)", section)
            self.assertIn("void FUN_000982b0(int param_1)", section)
            self.assertIn("archive afton.trk: ps2=1 entries, xbox=1 entries", section)
            self.assertIn("compare afton.trk/rd-alp.tex", section)

    def test_auto_lookup_from_map_and_docs(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            xbox_root = _make_xbox_fixture(Path(td))
            ctx = ds.load_xbox_context(xbox_root=xbox_root)
            mapping = ds.build_xbox_address_map(syms={}, xbox_ctx=ctx, root=ROOT)
            # Auto-discovered from compare/ps2_xbox_map.json
            self.assertIn("001779C0", mapping)
            self.assertEqual(mapping["001779C0"].xbox_addr, "000982B0")
            # Auto-discovered from docs/NATIVE_RENDERER.md
            self.assertIn("00214B68", mapping)
            self.assertEqual(mapping["00214B68"].xbox_addr, "000A8390")
            # Unmapped address stays absent
            self.assertNotIn("00999998", mapping)

    def test_graceful_fallback_when_xbox_absent(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            missing = Path(td) / "does_not_exist"
            ctx = ds.load_xbox_context(xbox_root=missing)
            self.assertFalse(ctx.available)
            self.assertIsNone(ctx.find_c_file("000982B0"))
            section = ds.format_xbox_section("000982B0", ctx, map_source="--xbox-addr")
            self.assertIn("graceful fallback", section)
            self.assertEqual(ds.xbox_list_status("000982B0", ctx), "0x000982B0")
            self.assertEqual(ds.xbox_list_status(None, ctx), "-")

    def test_cli_mapped_unmapped_and_missing_xbox(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            base = Path(td)
            xbox_root = _make_xbox_fixture(base)
            ps2_gh = base / "ps2_ghidra"
            ps2_gh.mkdir()
            (ps2_gh / "001779C0.c").write_text("void ps2_1779c0(void) {}\n", encoding="utf-8")

            # 1. Auto-mapped PS2 addr + unmapped PS2 addr -> --dump + --skeleton
            dump_mapped = base / "mapped_dossier.txt"
            skel_path = base / "skel.cpp"
            proc = subprocess.run(
                [
                    sys.executable,
                    str(SCRIPT_PATH),
                    "001779C0",
                    "00999998",
                    "--xbox-root",
                    str(xbox_root),
                    "--ghidra-out",
                    str(ps2_gh),
                    "--dump",
                    str(dump_mapped),
                    "--skeleton",
                    str(skel_path),
                ],
                capture_output=True,
                text=True,
                check=True,
            )
            self.assertIn("Wrote dossier:", proc.stdout)
            dossier = dump_mapped.read_text(encoding="utf-8")
            self.assertIn("Xbox: 0x000982B0 (via ps2_xbox_map.json)", dossier)
            self.assertIn("void FUN_000982b0(int param_1)", dossier)
            self.assertIn("void ps2_1779c0(void) {}", dossier)
            self.assertIn("FUNCTION 0x00999998", dossier)
            self.assertIn("Xbox: unmapped", dossier)

            skel = skel_path.read_text(encoding="utf-8")
            self.assertIn("@addr_ps2 0x001779C0 | @addr_xbox 0x000982B0", skel)
            self.assertIn("@addr_ps2 0x00999998 func_00999998", skel)

            # 2. Explicit --xbox-addr override on an unmapped PS2 addr
            dump_override = base / "override_dossier.txt"
            subprocess.run(
                [
                    sys.executable,
                    str(SCRIPT_PATH),
                    "00999998",
                    "--xbox-addr",
                    "000982B0",
                    "--xbox-root",
                    str(xbox_root),
                    "--ghidra-out",
                    str(ps2_gh),
                    "--dump",
                    str(dump_override),
                ],
                capture_output=True,
                text=True,
                check=True,
            )
            override_txt = dump_override.read_text(encoding="utf-8")
            self.assertIn("Xbox: 0x000982B0 (via --xbox-addr)", override_txt)
            self.assertIn("void FUN_000982b0(int param_1)", override_txt)

            # 3. Missing Xbox directory graceful fallback via CLI
            missing_xbox = base / "missing_xbox"
            dump_fallback = base / "fallback_dossier.txt"
            proc_fb = subprocess.run(
                [
                    sys.executable,
                    str(SCRIPT_PATH),
                    "00214B68",
                    "00999998",
                    "--xbox-root",
                    str(missing_xbox),
                    "--ghidra-out",
                    str(missing_xbox),
                    "--list",
                    "--dump",
                    str(dump_fallback),
                ],
                capture_output=True,
                text=True,
                check=True,
            )
            self.assertIn("0x00214B68", proc_fb.stdout)
            self.assertIn("0x000A8390", proc_fb.stdout)
            fb_txt = dump_fallback.read_text(encoding="utf-8")
            self.assertIn("graceful fallback", fb_txt)
            self.assertIn("Xbox: unmapped", fb_txt)

            # 4. Standalone --xbox-addr without PS2 address
            proc_xb = subprocess.run(
                [
                    sys.executable,
                    str(SCRIPT_PATH),
                    "--xbox-addr",
                    "000982B0",
                    "--xbox-root",
                    str(xbox_root),
                    "--list",
                ],
                capture_output=True,
                text=True,
                check=True,
            )
            self.assertIn("0x000982B0", proc_xb.stdout)
            self.assertIn("FUN_000982b0", proc_xb.stdout)


if __name__ == "__main__":
    unittest.main()
