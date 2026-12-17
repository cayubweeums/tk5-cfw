# tk5-cfw

First-party **100% native C11 custom firmware** and release channel for **TK5** (YCBT / JieLi AC632N / `q32s`) smart rings.

This repo compiles `app.bin` entirely from readable, relocatable C sources (`clang -target q32s` + `ld -m elf32q32s`), packages packer-valid CDN-shaped `.ufw` images directly via [`tools/pack_ufw.py`](./tools/pack_ufw.py), and provides a host dual-pass flasher that Home Assistant [`ycbt_ring`](https://github.com/cayubweeums/ha-ycbt-ring) follows via [`firmware.json`](./firmware.json) (schema 1 — see [FIRMWARE-CHANNEL.md](https://github.com/cayubweeums/ha-ycbt-ring/blob/main/docs/FIRMWARE-CHANNEL.md)).

## What this is

- **100% pure-C `app.bin` (`1,932 / 1,932` functions):** All BLE, YCBT, RCSP OTA, PPG/IMU/HR/HRV/SpO2, sleep-stage FSM, power/fuel-gauge, FatFS/USERLOG, and JieLi runtime modules compiled cleanly with `-std=c11 -Werror -Wall -Wextra` + minimal `src/boot/crt0.S` (`286,588 B`, `7,012 B` headroom under `MAX_APP_SIZE`).
- **Feature-flagged profiles ([`config/cfw_profiles.json`](./config/cfw_profiles.json)):**
  - `cfw-midsleep` (default, v1.23): native C mid-sleep stage `USERLOG` mirror (`S:2`…`S:6`) — zero binary cave patches.
  - `stock-1.20`: pure-C stock 1.20 functional parity target.
- **Template-free direct UFW packer ([`tools/pack_ufw.py`](./tools/pack_ufw.py)):** Builds `flash.bin` + CDN-shaped `.ufw` directly from compiled `app.bin` + BYO immutable vendor blobs (`uboot`, `cfg_tool.bin`, `ota.bin`, etc.).
- **Host dual-pass flasher** under `local-auth/` (BYO vendor auth `.so` — **not** redistributed here).

## What this is not

- Not a redistribution of SmartHealth CDN blobs, vendor bootloader/OTA blobs, or `libjl_ota_auth.so`.
- Not an in-HA flash yet — HA downloads + SHA-verifies; AE00 flash stays on the host flasher until portable auth lands in HA.

## Documentation

- **[docs/ARCHITECTURE.md](./docs/ARCHITECTURE.md)** — AC632N memory map, SRAM/ROM ABI, RTOS tasks, YCBT/RCSP protocols, and `src/` module guide.
- **[docs/BUILD.md](./docs/BUILD.md)** — Building pure-C profiles and template-free `.ufw` images.
- **[docs/FLASH.md](./docs/FLASH.md)** — Safe dual-pass BLE OTA flashing procedure.
- **[docs/ROADMAP.md](./docs/ROADMAP.md)** — Completed Phases 0–5 decompilation & CFW platform roadmap.

## Quick Start: Build from C

```bash
pip install pytest crcmod
python3 tools/fetch_q32s_toolchain.py

# Compile pure-C CFW app.bin (286,588 B)
python3 tools/build_app_elf.py --profile cfw-midsleep --out build/app.bin

# Pack into a CDN-shaped .ufw (after one-time --extract-blobs from a BYO UFW)
python3 tools/pack_ufw.py \
  --blobs-dir /path/to/tk5-vendor-blobs \
  --app build/app.bin \
  --out dist/tk5-cfw-1.23.ufw
```

## Point Home Assistant at this repo

1. Install / update [`ycbt_ring`](https://github.com/cayubweeums/ha-ycbt-ring) **≥ 0.1.15**.
2. Configure → Firmware source: **custom_repo**.
3. Custom firmware repo: `cayubweeums/tk5-cfw` (branch `main`, channel `stable`).
4. Install on the Update entity downloads + verifies the tip; use the host flasher below with the verified file under HA `.storage/ycbt_ring/firmware/`.

## Flash (any TK5)

Read **[docs/FLASH.md](./docs/FLASH.md)** first. Brick risk is real.

```bash
# 1. Place libjl_ota_auth.so (from SmartHealth APK) next to local-auth/
# 2. Preflight (no EnterUpdateMode)
python3 local-auth/ae00_ota_client.py preflight \
  --address AA:BB:CC:DD:EE:FF \
  --ufw dist/tk5-cfw-1.23.ufw

# 3. Dual-pass upgrade (explicit confirm)
python3 local-auth/ae00_ota_client.py upgrade \
  --address AA:BB:CC:DD:EE:FF \
  --ufw dist/tk5-cfw-1.23.ufw \
  --i-confirm-flash
```

Requires: Python 3.11+, `bleak`, live ADV ≥ ~−75 dBm, battery ≥ 30%, exact MAC + exact UFW.

## Channel index

[`firmware.json`](./firmware.json) is the source of truth for HA. GitHub Releases hold the `.ufw` assets; CI validates the index and cuts releases when `VERSION` bumps on `main`.

## Tests (required)

All tests live under [`tests/`](./tests/). They gate **every PR** and **every release** (CI job `Test` must be green; `main` requires that check).

```bash
pip install pytest crcmod
python3 -m pytest tests/ -q
```

Coverage: host C11 ASan/UBSan unit & stateful sleep/PPG/fuel-gauge simulation, `q32s` pure-C cross-build & shifted-VA relocation proofs, Phase 4 hygiene invariants, template-free direct UFW packing, app-FS/UFW CRC guards, E1 auth vector, `firmware.json` validation, flasher CLI safety, and no-vendor-`.so` tree guard.

## License

Apache-2.0 for original firmware C sources, host tools, and docs in this repository. Vendor auth libraries and OEM CDN/bootloader blobs remain their owners' property — supply your own.
