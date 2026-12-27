# What changed from SLOOP

Denpa FM-1 0.1 is a modified version of **SLOOP 2.8.5** (<https://github.com/isod89/sloop-fm1>, commit `bac9c05`). Changes made in
December 2026:

| File | Change |
|---|---|
| `firmware/src/ui_denpa.c` | new: Denpa's screen, the visualiser's 13th style and the one the FM-1 starts on |
| `firmware/src/gfx.c` | the KAMI color set, now the default; every color drawn is one of its 16 |
| `firmware/src/ui_input.c` | HOME goes back to Denpa from any page, and from Denpa to TRACKS |
| `firmware/src/ui_vis.c`, `panel.c`, `ui_draw.c`, `felucca.c` | 13 visualiser styles, Denpa first and on at power-on |
| `tools/gen_denpa.py`, `assets/denpa/`, `tools/build.py` | new: packs Denpa's pictures into the firmware |
| `tests/denpa_test.c`, `tests/ui_pages_test.c`, `tests/run_tests.sh` | new and changed tests |
| `web/editor.html` | KAMI in the list of color sets |
| `README.md`, `INSTALL.md`, `AI-INSTALL.md`, `CHANGES.md`, `docs/pictures/` | new; SLOOP's README is now `README-SLOOP.md` |

**Left out of this copy** (get them from SLOOP): its website (`docs/`), its Windows shortcuts (`INSTALL-SLOOP.bat`,
`OPEN-EDITOR.bat`, `build-sloop.ps1`) and its optional hip-hop sample pack (`assets/hiphop-pack`). SLOOP's documents here still
mention them. None is needed to build this firmware.
