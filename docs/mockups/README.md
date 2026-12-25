# UI mock-ups: index
For agents. Mock-ups define how a screen looks and behaves before it is built in C++. Nothing here is game code or shipped. Update this table in the same commit as any mock-up change.

| Feature | Where | Status | Spec |
|---|---|---|---|
| Workshop, mod manager, lobby mod sharing, hero shots | `workshop/to-build/index.html` | TO BUILD: signed off by the owner 2026-12-23. Workshop and My Mods are in the game; lobby, hero shots and own designs are not | `docs/WORKSHOP_SPEC.md` |
| Home, top bar, Quick Race, split-screen join, Custom rules | `main_menu/built/*.jpg`, first design in `main_menu/current/index.html` | BUILT: live in the game. The pictures show the final look; Quick Race moved past the page. Look and feel awaiting the owner | `main_menu/README.md` |
| Every other unified UI screen (Multiplayer, Career tab, Settings, Cheats, mod settings, pause, results, notices, Eves, AI difficulty, first start) | `unified_ui/to-build/index.html` | TO BUILD: signed off by the owner 2026-12-24. The screens are in the game; look and feel awaiting the owner | `unified_ui/README.md` |
| Polish pass: server browser, lobby grid, loading tips, dares, prizes, split-screen names, Career cars | `polish/to-build/index.html` | TO BUILD: signed off by the owner 2026-12-25 | `polish/README.md` |
| First run: finding, copying and checking the game's files | `first_run/current/index.html` | BUILT: `runtime/ui/setup_screen.cpp` | `first_run/README.md` |
| Dares and Feats, with the new Home tile | `feats_dares/to-build/index.html` | TO BUILD: signed off by the owner 2026-12-24 | `feats_dares/README.md` |
| Paint Shop: choosing and placing a vinyl | `paint_shop/current/index.html` | CURRENT: waiting for the owner | `paint_shop/README.md` |
| Workshop flow test | `workshop/archive/01-low-fidelity/index.html` | ARCHIVED: replaced by the above | same |
| Garage, Paint Shop, Parts, Design Library (81 screens) | `paint_shop/remaster/index.html` | BUILT in part: approved targets, check the acceptance file for what is live | `docs/PAINT_SHOP_*.md` |
| First Paint Shop sketches | `paint_shop/01_*.jpg` to `03_*.jpg`, `paint_shop/2399DCAB*.jpeg` | ARCHIVED: replaced by `remaster/`. Left in place | none |

## Folders for each feature
- `current/`: being designed. Exactly one version. Change it in place.
- `to-build/`: the owner has signed it off. Build this. Create by `git mv current to-build`.
- `archive/NN-name/`: replaced, or built and live. Never build from it.
Create a folder only when something goes in it. A new design round after sign-off starts a new `current/`; when it is signed off, the old `to-build/` moves to `archive/`.

## Rules
- Statuses: CURRENT, TO BUILD, BUILT, ARCHIVED. Only the owner's own words move something to TO BUILD.
- Research, then a low-fidelity flow tested by controls, then high fidelity with real game art, then sign-off, then C++.
- When a mock-up and its spec differ, follow the mock-up and fix the spec.
- Keep pictures as separate files beside the page so changes stay small. This repository is public: no real player names, codes, addresses or keys.
