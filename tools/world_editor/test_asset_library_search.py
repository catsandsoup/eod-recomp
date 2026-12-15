"""Asset Library search against both project and retail asset metadata."""

from dataclasses import replace
import os
import unittest
from unittest.mock import patch

from PySide6.QtCore import Qt
from PySide6.QtWidgets import QApplication

from blank_track import create_blank_test_track
from explorer_panel import ExplorerPanel, _asset_matches_search, _asset_search_api, _asset_search_matcher, _asset_search_terms


class TestAssetLibrarySearch(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.app = QApplication.instance() or QApplication(["asset-library-search-test"])

    def setUp(self) -> None:
        self.browser = ExplorerPanel(asset_library_docked=True)
        self.browser._start_thumb_worker = lambda _models: None
        self.addCleanup(self.browser.close)
        self.world = create_blank_test_track()
        template = next(iter(self.world.models.values()))
        self.world.models = {
            "mod:barrel_01.mod": replace(
                template, key="mod:barrel_01.mod", name="Steel Barrel", category="event-prop",
                subtype="Standalone MODL", textures=["paint_red.tex"],
                model_store="AFTON.TRK::barrel_01.mod", hash_hex="barrel-hash",
            ),
            "road:ramp": replace(
                template, key="road:ramp", name="Steel Ramp", category="Roads",
                subtype="Procedural Road", textures=[], model_store="procedural:road", hash_hex="ramp-hash",
            ),
        }
        self.browser.set_world(self.world)
        self.browser.set_universal_catalog([
            {"key": "univ:wood", "name": "Wooden Barrel", "category": "props", "subtype": "MODL",
             "archive_rel": "DATA/RES/PART.RES", "member": "barrel_02.mod", "geometry_hash": "wood-hash"},
        ])
        self.browser.btn_universal_lib.setChecked(True)

    def keys(self) -> list[str]:
        grid = self.browser.model_grid
        return [grid.item(i).data(Qt.ItemDataRole.UserRole) for i in range(grid.count())]

    def test_metadata_filters_apply_to_track_assets_and_disc_catalog(self) -> None:
        cases = {
            "sTEEl barrel": ["mod:barrel_01.mod"],
            "-steel barrel": ["univ:wood"],
            'tag:"Procedural Road"': ["road:ramp"],
            "tag:props file:barrel -file:*_01.mod": ["univ:wood"],
            "file:barrel": ["mod:barrel_01.mod", "univ:wood"],
            "file:*_01": ["mod:barrel_01.mod"],
            "file:data/res/part": ["univ:wood"],
            "file:*.trk": ["mod:barrel_01.mod"],
            "mod:": ["road:ramp"],
            "-mod:": ["mod:barrel_01.mod", "univ:wood"],
            '"Steel Barrel" tag:event-prop paint_red': ["mod:barrel_01.mod"],
        }
        for query, expected in cases.items():
            with self.subTest(query=query):
                self.browser.model_search.setText(query)
                self.assertEqual(self.keys(), expected)

    def test_invalid_filters_keep_the_last_results_and_selection(self) -> None:
        self.browser.model_search.setText("steel barrel")
        self.browser.model_grid.setCurrentRow(0)
        for query in ("tag:", "file:", "mod:unknown", 'tag:"procedural', "unknown:filter"):
            with self.subTest(query=query):
                self.browser.model_search.setText(query)
                self.assertEqual(self.keys(), ["mod:barrel_01.mod"])
                self.assertEqual(self.browser.current_model_key(), "mod:barrel_01.mod")
                self.assertFalse(self.browser.asset_search_error.isHidden())
        self.browser.model_search.setText("barrel")
        self.assertTrue(self.browser.asset_search_error.isHidden())
        self.assertEqual(self.browser.current_model_key(), "mod:barrel_01.mod")

    def test_foliage_category_filters_retail_vegetation_and_tagged_imports(self) -> None:
        template = self.world.models["mod:barrel_01.mod"]
        for key, name, category, texture, source in (
            ("reeds", "Reeds", "billboard", "reeds2.tex", "AFTON.TRK::track.grf"),
            ("crowd", "Spectators", "billboard", "p3.tex", "AFTON.TRK::track.grf"),
            ("import", "Grasses", "Foliage", "new_cutout.png", "import:grasses.fbx"),
        ):
            self.world.models[key] = replace(template, key=key, name=name, category=category,
                                             textures=[texture], model_store=source, hash_hex=key)
        self.browser.set_world(self.world)
        self.browser.set_universal_catalog([
            {"key": "univ:tree", "name": "Trackside tree", "category": "Track Props",
             "archive_rel": "DATA/TRACKS/ANOKA.TRK", "textures": ["an-trd04.tex"]},
            {"key": "univ:grass", "name": "Ground Surface", "category": "Foliage",
             "archive_rel": "DATA/TRACKS/BAXTER.TRK", "textures": ["grass1.tex"]},
        ])
        selector = self.browser.model_filter
        selector.setCurrentIndex(selector.findData("foliage"))
        self.assertEqual(self.keys(), ["reeds", "import", "univ:tree"])
        self.browser.model_search.setText("tree")
        self.assertEqual(self.keys(), ["univ:tree"])
        self.browser.model_search.clear()
        self.browser.btn_universal_lib.setChecked(False)
        self.assertEqual(self.keys(), ["reeds", "import"])
        selector.setCurrentIndex(selector.findData("all"))
        self.assertIn("crowd", self.keys())

    def test_compiled_matcher_preserves_glob_and_unicode_rules(self) -> None:
        if _asset_search_api() is None:
            if os.getenv("EOD_TEST_NATIVE_ASSET_SEARCH") == "1":
                self.fail("Build the native asset matcher into eod_native_kit before running this test")
            self.skipTest("The compiled asset matcher is not installed")
        asset = dict(name="Große Rampe", category="Straße", subtype="Café",
                     files=(r"DATA\RES\PARTÖ.RES", "cone_é.mod", "cone_-2.mod", "trailer_😀.mod"),
                     textures=["aßen.tex"], project_asset=True)
        for query in ('"GROSSE RAMPE" mod:', "tag:STRASSE", "tag:CAFÉ aSSen.tex",
                      r"file:data\res\part?", "file:cone_?.mod", "file:trailer_?.mod",
                      "file:cone_[éz].mod", "file:cone_[!a-z].mod", "file:cone_[z-a].mod",
                      "file:cone_[-]2.mod", "file:cone_[-?]2.mod", "file:[not-a-class", "-mod:",
                      "-file:cone* -file:trailer*", "file:*é"):
            with self.subTest(query=query):
                terms = _asset_search_terms(query)
                expected = _asset_matches_search(terms, **asset)
                with patch("explorer_panel._asset_matches_search", side_effect=AssertionError("Used Python fallback")):
                    with _asset_search_matcher(terms) as matches:
                        self.assertEqual(matches(**asset), expected)

    def test_new_query_resets_page_while_catalog_refresh_preserves_it(self) -> None:
        template = self.world.models["road:ramp"]
        self.world.models = {
            f"road:{i}": replace(template, key=f"road:{i}", name=f"Ramp {i}")
            for i in range(405)
        }
        self.browser.set_world(self.world)
        self.browser.next_assets.click()
        self.browser.model_grid.setCurrentRow(0)
        self.assertEqual(self.browser.current_model_key(), "road:400")
        self.browser.set_universal_catalog([])
        self.assertEqual(self.browser._asset_page, 1)
        self.assertEqual(self.browser.current_model_key(), "road:400")
        self.browser.model_search.setText("tag:roads 404")
        self.assertEqual(self.browser._asset_page, 0)
        self.assertEqual(self.keys(), ["road:404"])


if __name__ == "__main__":
    unittest.main()
