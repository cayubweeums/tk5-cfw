# Build & Packaging Guide (100% Pure-C Firmware)

`tk5-cfw` compiles and links `app.bin` **100% from native C11 sources** under `src/` (`56` firmware code modules + `5` `src/data/*.c` table/layout modules + minimal `src/boot/crt0.S`) using the JieLi `q32s` `clang` + `ld` toolchain, then packages a packer-valid, CDN-shaped `.ufw` image via [`tools/pack_ufw.py`](../tools/pack_ufw.py).

This repository does **not** ship stock CDN blobs, decrypted flash dumps, or vendor auth `.so` files. Release `.ufw` artifacts are built in CI and attached to GitHub Releases; Home Assistant [`ycbt_ring`](https://github.com/cayubweeums/ha-ycbt-ring) follows [`firmware.json`](../firmware.json).

See **[ARCHITECTURE.md](./ARCHITECTURE.md)** for the AC632N memory map, RTOS task model, and `src/` module guide, and **[ROADMAP.md](./ROADMAP.md)** for the completed decompilation milestones.

---

## 1. Prerequisites

```bash
# Python test & packaging dependencies
pip install pytest crcmod

# Fetch & verify pinned JieLi q32s clang/ld toolchain (~/.cache/tk5-cfw/jieli-toolchain)
python3 tools/fetch_q32s_toolchain.py
```

---

## 2. Compiling `app.bin` (Pure-C Profiles)

Build profiles live in [`config/cfw_profiles.json`](../config/cfw_profiles.json):

```bash
# List available build profiles (cfw-midsleep, stock-1.20)
python3 tools/build_app_elf.py --list-profiles

# Build CFW v1.23 (CONFIG_TK5_MIDSLEEP_USERLOG=1, 286,588 B <= 293,600 B limit)
python3 tools/build_app_elf.py \
  --profile cfw-midsleep \
  --out build/tk5-cfw-1.23-app.bin \
  --out-elf build/tk5-cfw-1.23-app.elf

# Build pure-C Stock-1.20 functional parity image (all CFW flags off, 286,540 B)
python3 tools/build_app_elf.py \
  --profile stock-1.20 \
  --out build/tk5-stock-1.20-app.bin \
  --out-elf build/tk5-stock-1.20-app.elf

# Override individual feature flags on the command line
python3 tools/build_app_elf.py \
  --profile cfw-midsleep \
  -DCONFIG_TK5_FW_MINOR=24 \
  --out build/tk5-cfw-1.24-app.bin
```

---

## 3. Template-Free Direct UFW Packaging (`tools/pack_ufw.py`)

A `.ufw` requires immutable BYO vendor bootloader/OTA blobs (`uboot.bin`, `cfg_tool.bin`, `EXT_RESERVED` + `p11_code.bin`, `ota.bin`, `isd_config.ini`, `script.ver`, `blimit.bin`, `tail.bin`) — **never** a prior `app.bin`.

### Step A: One-time BYO vendor blob extraction

```bash
python3 tools/pack_ufw.py \
  --extract-blobs /path/to/byo-update.ufw \
  --blobs-dir /path/to/tk5-vendor-blobs
```

This extracts ONLY the immutable vendor blobs + `manifest.json` (`app.bin` is intentionally omitted).

### Step B: Pack any pure-C `app.bin` directly into `.ufw`

```bash
python3 tools/pack_ufw.py \
  --blobs-dir /path/to/tk5-vendor-blobs \
  --app build/tk5-cfw-1.23-app.bin \
  --out dist/tk5-cfw-1.23.ufw
```

Or compile + pack in one command using `scripts/ci_build_release_ufw.py`:

```bash
# Template-free build from BYO vendor blobs directory (or set TK5_VENDOR_BLOBS_DIR)
python3 scripts/ci_build_release_ufw.py \
  --profile cfw-midsleep \
  --blobs-dir /path/to/tk5-vendor-blobs \
  --version 1.23 \
  --out dist/tk5-cfw-1.23.ufw

# Or build pure-C stock-1.20 parity UFW
python3 scripts/ci_build_release_ufw.py \
  --profile stock-1.20 \
  --blobs-dir /path/to/tk5-vendor-blobs \
  --version 1.20 \
  --out dist/tk5-stock-1.20.ufw
```

---

## 4. CI / Release Path (No Committed `.ufw`)

In GitHub Actions CI, `scripts/ci_build_release_ufw.py` compiles `app.bin` purely from C (`--profile cfw-midsleep`) and packs `dist/tk5-cfw-<ver>.ufw` using either `TK5_VENDOR_BLOBS_DIR` (direct template-free `tools/pack_ufw.py`) or a cached prior-release envelope (`TK5_UFW_TEMPLATE` / `firmware.json` URL), then verifies every app-FS directory CRC (`0x2000`, `0x2020`, `0x2040`), trailing SDFILE chain CRC, and UFW container CRC.

`scripts/prepare_release.py` (semantic-release `prepareCmd`) invokes the builder and updates `VERSION`, `package.json`, `firmware.json`, and `dist/*.sha256`.

---

## 5. Verification & Tests

```bash
# Run full host ASan/UBSan unit + stateful simulation + q32s cross-build + UFW packer test suite
python3 -m pytest tests/ -q
```

Test layers enforced on every PR:
1. **Host C11 ASan/UBSan unit & stateful simulation tests** (`tests/test_host_c_units.py`, `tests/c/test_tk5_units.c`, `tests/c/test_sleep_ppg_sim.c`).
2. **`q32s` cross-compile, relocation & hygiene invariants** (`tests/test_phase4_pure_c_hygiene.py`, `tests/test_phase2_cross_invariants.py`, `tests/test_phase1_relocatable.py`).
3. **Direct UFW packer, CRC & anti-brick guards** (`tests/test_phase5_pack_ufw.py`, `tests/test_packer_invariants.py`, `tests/test_firmware_json.py`).

---

## 6. Flash

See **[FLASH.md](./FLASH.md)**. Never flash without an exact MAC opt-in and `--i-confirm-flash`. Vendor `libjl_ota_auth.so` is BYO and never redistributed.
