# Rebuild (matching tree → CDN-shaped UFW)

This repo ships the Gate A **matching** sources used to stitch a stock-sized
`app.bin` and reseal a CDN-shaped `.ufw`. It does **not** ship stock CDN blobs,
`frame/update.ufw`, decrypted flash, vendor auth `.so`, or probe/UFW scratch
under `q32s-out/` (only `q32s-out/matching/c/`).

## Layout

| Path | Role |
| --- | --- |
| `asm/FUN_*.s` | MATCHING stock bytes (Gate A INCLUDE_ASM). |
| `q32s-out/matching/c/FUN_*.c` | Same units as clang-friendly MATCHING C (`.byte` asm payloads). |
| `src/ycbt/` | Readable / NON_MATCHING firmware-facing wrappers. |
| `src/stubs/`, `src/link/` | ROM declare-only stubs + link-smoke helpers (not flashable). |
| `tools/ufw_cdn_shape.py` | Parse / reseal CDN-shaped UFW. |
| `tools/dress_rehearsal_ufw.py` | Patch plaintext app into CDN flash keystream → reseal. |
| `tools/build_from_tree_cdn_ufw.py` | Orchestrates stitch → dress-rehearsal (needs stitch helpers locally). |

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

## Flash

See [FLASH.md](./FLASH.md). Never flash without an exact MAC opt-in and
`--i-confirm-flash`. Vendor `libjl_ota_auth.so` is BYO — not redistributed.
