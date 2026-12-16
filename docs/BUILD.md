# Rebuild (matching tree → CDN-shaped UFW)

This repo ships the Gate A **matching** sources used to stitch a stock-sized
`app.bin` and reseal a CDN-shaped `.ufw`. It does **not** ship stock CDN blobs,
`frame/update.ufw`, decrypted flash, vendor auth `.so`, or probe/UFW scratch
under `q32s-out/` (only `q32s-out/matching/c/`). Tip `.ufw` blobs are **not**
committed — CI and semantic-release build them and attach to the GitHub Release.
Home Assistant reads `firmware.json` (raw.githubusercontent.com) and downloads
`ufw_url` from `releases/download/…`.

For the plan to replace this binary-overlay + cave-patch pipeline with a full
relocatable native C build, see **[ROADMAP.md](./ROADMAP.md)**.

## Layout

| Path | Role |
| --- | --- |
| `asm/FUN_*.s` | MATCHING stock bytes (Gate A INCLUDE_ASM). |
| `q32s-out/matching/c/FUN_*.c` | Same units as clang-friendly MATCHING C (`.byte` asm payloads). |
| `src/ycbt/` | Readable / NON_MATCHING firmware-facing wrappers. |
| `src/stubs/`, `src/link/` | ROM declare-only stubs + link-smoke helpers (not flashable). |
| `tools/ufw_cdn_shape.py` | Parse / reseal CDN-shaped UFW. |
| `tools/stitch_from_asm.py` | Overlay `asm/` onto stock app plaintext. |
| `tools/patch_intent_midsleep.py` | Intentional mid-sleep USERLOG patch. |
| `tools/sfc_flash.py` | SFC encrypt/decrypt type-0 flash keystream. |
| `tools/dress_rehearsal_ufw.py` | Patch plaintext app into CDN flash keystream → reseal. |
| `scripts/ci_build_release_ufw.py` | CI/desk: stitch → intent → SFC reseal into tip envelope. |

## CI / release path (no committed `.ufw`)

Release and Test jobs build the tip UFW in CI:

1. **Template envelope** — previous tip CDN UFW (`TK5_UFW_TEMPLATE`, or download
   tip `ufw_url` from `firmware.json`, or a local `dist/tk5-cfw-*.ufw`).
2. **`stitch_from_asm`** — overlay Gate A `asm/` payloads onto the decrypted app.
3. **Intent patch** — mid-sleep USERLOG (and related) edits.
4. **SFC reseal** — re-encrypt type-0 flash and reseal CDN-shaped UFW.

```bash
python3 scripts/ci_build_release_ufw.py \
  --version 1.22.1 \
  --out dist/tk5-cfw-1.22.1.ufw
```

`scripts/prepare_release.py` (semantic-release `prepareCmd`) calls that builder,
then updates `VERSION`, `package.json`, `firmware.json`, and `dist/*.sha256`.
GitHub Release assets are the built `.ufw` + `.sha256`; git does **not** track
`.ufw` blobs (`dist/*.ufw` is gitignored).

Pytest uses `tests/conftest.py` to run the same builder when tip `dist/` is
missing, then checks tip sha/size against `firmware.json` (brick-prevention).

## Soft rebuild (reseal only)

Requires BYO inputs next to the tree (gitignored):

- `frame/update.ufw` — CDN-shaped template (type-0 flash 307200 B)
- `frame/decrypted.bin` — fwunpack plaintext matching that template
- a 291632-byte plaintext `app.bin` (stock or intentional CFW)

```bash
python3 tools/dress_rehearsal_ufw.py --self-check   # needs template + decrypted
python3 tools/dress_rehearsal_ufw.py \
  --app path/to/app.bin \
  --out path/to/out.ufw
```

Self-check must print `OK dress-rehearsal self-check` when the stock app slot
is resealed byte-identical to the template.

## Full from-tree build

`tools/build_from_tree_cdn_ufw.py` expects additional local stitch/verify helpers
(`tools/stitch_matching_appbin.py`, `tools/verify_matching_kind_c.py`) that
assemble `asm/` into `q32s-out/matching/stitched-app.bin`. Those helpers are
lab-side until published separately; with a ready stitched app:

```bash
python3 tools/build_from_tree_cdn_ufw.py --skip-stitch --skip-verify-kind-c \
  --out path/to/from-tree-cdn.ufw
```

Stock-identical stitch must yield app sha
`428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56` and a UFW
byte-identical to the CDN template.

Prefer `scripts/ci_build_release_ufw.py` for tip rebuilds that must match the
published channel (template download + SFC reseal).

## Flash

See [FLASH.md](./FLASH.md). Never flash without an exact MAC opt-in and
`--i-confirm-flash`. Vendor `libjl_ota_auth.so` is BYO — not redistributed.
