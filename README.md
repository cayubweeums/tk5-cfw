# tk5-cfw

First-party custom firmware channel for **TK5** (YCBT / JieLi AC632N) smart rings.

This repo publishes CDN-shaped `.ufw` images and a host dual-pass flasher that Home Assistant [`ycbt_ring`](https://github.com/cayubweeums/ha-ycbt-ring) can follow via [`firmware.json`](./firmware.json) (schema 1 — see [FIRMWARE-CHANNEL.md](https://github.com/cayubweeums/ha-ycbt-ring/blob/main/docs/FIRMWARE-CHANNEL.md)).

## What this is

- Packer-valid, CDN-shaped UFW builds (not fat `isd_download -output-ufw` wrappers).
- Optional intentional CFW: mid-sleep stage USERLOG `S:2`…`S:6` (deviceInfo **1.22**).
- Host flasher scripts under `local-auth/` (BYO vendor auth `.so` — **not** redistributed here).

## What this is not

- Not a redistribution of SmartHealth CDN blobs or `libjl_ota_auth.so`.
- Not yet 100% compiled readable C — today's builds use the binary-overlay + cave-patch pipeline; see **[docs/ROADMAP.md](docs/ROADMAP.md)** for the path to a full native C codebase.
- Not an in-HA flash yet — HA downloads + SHA-verifies; AE00 flash stays on the host flasher until portable auth lands in HA.

## Point Home Assistant at this repo

1. Install / update [`ycbt_ring`](https://github.com/cayubweeums/ha-ycbt-ring) **≥ 0.1.15**.
2. Configure → Firmware source: **custom_repo**.
3. Custom firmware repo: `cayubweeums/tk5-cfw` (branch `main`, channel `stable`).
4. Install on the Update entity downloads + verifies the tip; flash stops with `ae00_auth_unavailable` until native auth is in HA — use the host flasher below with the verified file under HA `.storage/ycbt_ring/firmware/`.

## Flash (any TK5)

Read **[docs/FLASH.md](docs/FLASH.md)** first. Brick risk is real.

```bash
# 1. Place libjl_ota_auth.so (from SmartHealth APK) next to local-auth/
# 2. Preflight (no EnterUpdateMode)
python3 local-auth/ae00_ota_client.py preflight \
  --address AA:BB:CC:DD:EE:FF \
  --ufw dist/tk5-cfw-1.22.ufw

# 3. Dual-pass upgrade (explicit confirm)
python3 local-auth/ae00_ota_client.py upgrade \
  --address AA:BB:CC:DD:EE:FF \
  --ufw dist/tk5-cfw-1.22.ufw \
  --i-confirm-flash
```

Requires: Python 3.11+, `bleak`, live ADV ≥ ~−75 dBm, battery ≥ 30%, exact MAC + exact UFW.

## Matching sources (rebuild)

Published Gate A trees: [`asm/`](./asm/), [`q32s-out/matching/c/`](./q32s-out/matching/c/), and readable wrappers under [`src/`](./src/). Host reseal tooling: [`tools/dress_rehearsal_ufw.py`](./tools/dress_rehearsal_ufw.py), [`tools/build_from_tree_cdn_ufw.py`](./tools/build_from_tree_cdn_ufw.py), [`tools/ufw_cdn_shape.py`](./tools/ufw_cdn_shape.py). Brief rebuild notes: **[docs/BUILD.md](docs/BUILD.md)**. Full native C decompilation roadmap: **[docs/ROADMAP.md](docs/ROADMAP.md)**. Stock CDN template / decrypted flash / vendor `.so` are BYO — not in this repo.

## Channel index

[`firmware.json`](./firmware.json) is the source of truth for HA. GitHub Releases hold the `.ufw` assets; CI validates the index and cuts releases when `VERSION` bumps on `main`.

## Tests (required)

All tests live under [`tests/`](./tests/). They gate **every PR** and **every release** (CI job `Test` must be green; `main` requires that check).

```bash
pip install pytest crcmod
python3 -m pytest tests/ -q
```

Coverage today: E1 auth vector (no vendor `.so`), `firmware.json` + tip UFW sha/size, CDN UFW parse, flasher CLI safety (no lab MAC defaults, `--i-confirm-flash` required), no-vendor-`.so` tree guard.

## License

Apache-2.0 for original host tools and docs in this repository. Vendor auth libraries and OEM CDN images remain their owners’ property — supply your own.
