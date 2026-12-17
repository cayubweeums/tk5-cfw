# Roadmap: Full Native C Decompilation & CFW Platform

This document defines the path from the current **binary byte-overlay + cave-patch** pipeline (v1.23.0) to a **100% native, readable, relocatable C** firmware codebase for the TK5 (YCBT / JieLi AC632N) smart ring with stock 1.20 functional parity.

## North Star (Definition of Done)

- **100% native, readable C for `app.bin`:** Every function, data table, string, and state object in `app.bin` is written in clean, typed, domain-named C — no `.byte` hex wrappers, no `INCLUDE_ASM` residuals, no `FUN_01eXXXXX` symbols, and no hardcoded RAM/MMIO magic casts.
- **Real cross-compilation & relocatable linking:** `clang -target q32s` + `ld -m elf32q32s` compiles and links `app.bin` from `src/` using a real AC632N linker script and mask-ROM symbol table, so changing function sizes or adding CFW features works like any normal embedded C project.
- **Functional parity with stock 1.20:** Compiled firmware does **not** need to be byte-identical to stock 1.20 once relocatable, but must pass host unit tests and on-ring hardware parity checks (BLE ADV/GATT, YCBT commands, history, PPG live/periodic, IMU/wear, sleep FSM, battery/power, FatFS, and OTA recovery).
- **Zero binary cave patches:** Custom features (starting with the v1.23 mid-sleep `USERLOG` mirror currently in `tools/patch_intent_midsleep.py`) live as normal, feature-flagged C code in `src/`.

### Explicit Scope Boundaries

- **Mask ROM (`0x020xxxxx`–`0x021xxxxx`):** Lives in AC632N silicon and is never compiled into `app.bin`. We treat it as an external ABI bound through a complete linker script (`rom_symbols.ld`) and typed headers (`include/ac632n/rom_api.h`).
- **Bootloader & OTA loader (`uboot` in `flash.bin` `0x0000`–`0x2000`, `ota.bin` 225 KB, `blimit.bin`, `script.ver`, `tail.bin`):** Kept as untouched vendor bootloader/container blobs so the pass-2 BLE OTA recovery path remains intact while iterating on `app.bin`. Decompiling `ota.bin` or `uboot` is out of scope unless explicitly opened as a separate track later.
- **No redistributed OEM secrets/blobs:** Stock CDN templates and `libjl_ota_auth.so` remain BYO and out of git.

---

## Baseline Snapshot (Measured at v1.23.0)

| Metric | Current State | Target |
| --- | --- | --- |
| `app.bin` byte census (`291,632 B` total) | `146,666 B` (`50.3%`) in `units.json`; `144,966 B` (`49.7%`) uncovered template bytes | `291,632 / 291,632 B` (`100%`) classified |
| Tracked units (`1,349` in `units.json`) | `44` pure C (`442 B`, `≤24 B` leaves), `33` inline-asm mnemonics (`600 B`), `1,262` `.byte` hex wrappers (`145,680 B`), `10` `asm/`-only sleep-FSM (`3,950 B`) | `0` `.byte` / `INCLUDE_ASM` units; `100%` native C |
| Readable drafts in `src/ycbt/` | `53` `.c` files (`~5,922` code lines, `~395` `tk5_*` `NON_MATCHING` drafts, `2,024` hex addresses, `513` `uintptr_t` casts) — **not compiled or linked** | Compiled, typed, linked into `app.bin` |
| Build & link pipeline | Pure-Python template decrypt → `asm/*.s` fixed-VA byte overlay → 68 B pre-assembled cave patch → CRC refresh → SFC reseal | `clang -target q32s` + `ld -m elf32q32s` → `app.bin` → UFW packer in CI |
| Relocatable `app.bin` booted on hardware | No (fixed stock VAs required) | Yes |
| Verification model | Exact SHA-256 match against stock/tip `app.bin` & `.ufw` | Host unit/sanitizer tests + ELF/CRC invariants + scripted hardware smoke suite |

### Honest Progress Rules

Earlier trackers counted `.byte` wrappers as `kind=c` (`99%`) and uncompiled `src/ycbt/` drafts as readable coverage. Going forward, only five metrics count toward completion:

1. **Census Coverage (`%` of `291,632 B`):** bytes classified as code, `.rodata`, `.data`, or padding with zero overlaps or unowned gaps.
2. **Relocatable Link (`Yes`/`No`):** `app.bin` linked from symbolic sources with shifted VAs boots and passes hardware parity.
3. **Compiled Native C (`%` of code bytes):** bytes of `app.bin` compiled from real C (excluding `.byte` wrappers and inline-asm function bodies) and actively linked into the flashed `.ufw`.
4. **Named & Typed Coverage (`%` of compiled symbols):** compiled functions and globals with domain names, typed structs, and zero `FUN_*` / raw hex RAM casts.
5. **Template-Free `app.bin` (`Yes`/`No`):** `app.bin` builds cleanly without extracting stock code/rodata bytes from a prior `.ufw`.

---

## Strategy: Relocatable-First, Incremental Swap

Rewriting 1,300+ functions into C before ever linking or booting would create an undebuggable big-bang failure. Instead, this roadmap follows the proven console/embedded decomp order:

1. **Account for 100% of `app.bin`** (code, data, ROM calls, RAM layout) before rewriting logic.
2. **Make the entire `app.bin` relocatable from symbolic assembly + lifted data first**, then prove a **shifted-VA** build boots and passes full hardware checks.
3. **Swap one subsystem at a time** from assembly to compiled C, testing every slice on host CI and real hardware with instant rollback to the prior known-good `.ufw`.

Safety invariants across all phases:
- Never modify `uboot` or `ota.bin` during `app.bin` phases; keep BLE OTA recovery intact.
- Keep automated pre-flash guards for section bounds, ROM-pinned RAM collisions, app-FS directory CRCs (`0x2020` / `0x2000`), and UFW header/list CRCs.

---

## Phase Overview

| Phase | Milestone | Status | Primary Exit Gate |
| --- | --- | --- | --- |
| **Phase 0** | Complete binary census & ABI discovery | Done | `100%` of `291,632 B` classified; complete ROM + RAM + MMIO maps |
| **Phase 1** | Reproducible `q32s` build & relocatable asm baseline | Done (CI verified) | Shifted-VA relinked `app.bin` links/packs cleanly; stock-order SHA-256 identical (hardware flash gated on opt-in) |
| **Phase 2** | Core types, peripheral headers & non-SHA test harness | Done (CI verified) | Shared headers + host sanitizer tests + CI cross-build + dry-run smoke suite green |
| **Phase 3** | Incremental C lift: TK5 product & CFW subsystems | Done (CI verified) | All 1,932/1,932 app functions compiled from native C (286,648 B < 293,600 B); cave patcher retired |
| **Phase 4** | Remaining SDK / FatFS / DSP / glue lift to 100% C | Done (CI verified) | 100% pure-C build (`src/boot/crt0.S` + 61 C TUs, 286,588 B, 0 `asm/reloc/*.S` linked); `0` `.byte` C wrappers; `0` `FUN_01e*` in `src/`/`include/`; Gate A scaffolding removed |
| **Phase 5** | Template-free packaging & extensible CFW platform | Done (CI verified) | Direct `tools/pack_ufw.py` + `config/cfw_profiles.json` (`cfw-midsleep`/`stock-1.20`) + ASan stateful sim (`tests/c/test_sleep_ppg_sim.c`) + `docs/ARCHITECTURE.md` / `BUILD.md` / `README.md` |
| **Phase 6** | Pre-flash ABI safety, unified host/FW build, readable C & HW parity | In progress (CI/code complete; HW flash gated) | `tests/test_phase6_abi_safety.py` (ISRs, libgcc, sret, cross-TU arity, `.data_code` RAM bounds, hygiene ratchet) + 9 host-tested TUs linked/called in firmware + `include/tk5/fw_api.h` & readable product C + `docs/FLASH.md` runbook; live spare-ring flash pending user MAC+UFW opt-in |

---

## Phase 0 — Complete Binary Census & ABI Discovery

**Goal:** Eliminate the `49.7%` (`144,966 B`) blind spot in `app.bin` and capture the exact external ABI required by a real linker.

### Deliverables

1. **100% `app.bin` region map (`0x1E00120`–`0x1E47450`):**
   - Classify the leading `316 B` entry/header (`0x1E00120`–`0x1E0025C`) and trailing `11,050 B` (`0x1E44926`–`0x1E47450`).
   - Disassemble and recover all unlisted/truncated code in the multi-KB inter-unit gaps (notably `0x1E1BEEC`–`0x1E1D1F0`, `0x1E280D8`–`0x1E29154`, `0x1E32D56`–`0x1E33B00`, `0x1E29B40`–`0x1E2A750`, `0x1E1E530`–`0x1E1F0B6`, `0x1E31062`–`0x1E31B46`, `0x1E1AFAA`–`0x1E1BA04`, `0x1E2DB42`–`0x1E2E50C`, `0x1E21004`–`0x1E21940`).
   - Classify `.rodata` string tables, algorithm descriptors, GATT/ATT tables, jump tables (`tbb`), and initialized `.data` (including `0x1E35C70`–`0x1E39BF0` and `0x1E39BF8`–`0x1E3A5F8`).
   - Resolve the `54` overlapping unit entries in `q32s-out/matching/units.json`.
2. **Exhaustive mask-ROM symbol census:**
   - Extract every call/jump target outside `0x1E00120`–`0x1E47450` (all `0x020xxxxx` / `0x021xxxxx` targets).
   - Generate `linker/rom_symbols.ld` (`PROVIDE(...)` address bindings) and seed `include/ac632n/rom_api.h` with verified signatures/arities.
3. **Exhaustive RAM & MMIO map:**
   - Catalog every low-RAM reference (`0x0000`–`0xFFFF`) and separate **ROM/uboot-owned fixed slots** (e.g. `0x4AF8`, `0x4B44`, `0x4B4C`/`0x4B50`, `0x3B04`–`0x3EDE`, `0x4504`, `0xA78`) from **app-owned `.bss`/`.data`** that the linker may freely relocate.
   - Catalog every MMIO register access (`0x1Axxxx`, `0x1Cxxxx`, `0x1Exxxx`).
4. **SDK vs OEM boundary inventory:**
   - Tag every function as TK5 OEM product code vs JieLi SDK / RTOS / BLE / FatFS / libgcc runtime.
   - Decide per SDK component whether to match against public `fw-AC63_BT_SDK` sources/headers or lift directly from `app.bin`.

### Exit Gate

- Automated verification script reports `291,632 / 291,632 B` (`100%`) accounted for, `0` overlapping unit spans, `0` unmapped ROM targets, and a reviewed `RAM` ownership table (pinned vs relocatable).

---

## Phase 1 — Reproducible `q32s` Build & Relocatable Assembly Baseline

**Goal:** Replace `tools/stitch_from_asm.py` fixed-VA byte overlaying with a real `clang -target q32s` + `ld -m elf32q32s` link of the entire `app.bin`, and prove on hardware that moving function addresses does not break boot or ring behavior.

### Deliverables

1. **Reproducible toolchain:**
   - Pin the `q32s` LLVM/clang + binutils toolchain version and wire it into both local dev builds and GitHub Actions (replacing the lab-only `$JIELI_Q32S` path in `src/link/README.md`).
2. **AC632N linker script (`linker/ac632n_app.ld`):**
   - Places the `app.bin` entry/header at `0x1E00120`, `.text`/`.rodata` in XIP flash within the flash partition ceiling, `.data`/`.bss` in app RAM, and `NOLOAD` fixed sections for ROM-owned RAM slots.
   - Includes `ASSERT(...)` guards so overflow into `cfg_tool.bin` or ROM-reserved RAM fails the build immediately.
3. **Symbolic disassembly (`asm/` → relocatable `.s` + `.rodata`):**
   - Convert every `.byte` unit and Phase-0 discovered code/data region into symbolic `q32s` assembly where intra-`app.bin` calls (`bf f3` / `80/81 f3`), branches, jump tables, literal loads, and data pointers resolve via linker symbols rather than hardcoded addresses.
4. **Dynamic-size `app.bin` packaging:**
   - Update `tools/dress_rehearsal_ufw.py` and `scripts/ci_build_release_ufw.py` so `app.bin` length is no longer hardcoded to `291,632 B` — dynamically update the `app.bin` directory entry (`0x2020`), `app_area_head` (`0x2000`), and both header/data CRCs while asserting the image stays within the flash area before `cfg_tool.bin`.

### Exit Gate

1. **Identity check:** Linking symbolic `.s` + `.rodata` in stock order reproduces stock `app.bin` (`428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56`) byte-for-byte.
2. **Relocation proof on hardware:** Reordering modules / inserting a 16-byte padding shift so downstream VAs move produces a valid `.ufw`, flashes via dual-pass OTA, boots on a TK5 ring, and passes the full hardware parity checklist (including a subsequent OTA flash back to stock/tip).

---

## Phase 2 — Core Types, Memory Model, Peripheral Headers & Test Harness

**Goal:** Put clean C interfaces and non-SHA verification in place *before* mass C decompilation so every lifted module is readable, maintainable, and safely testable.

### Deliverables

1. **Shared headers under `include/`:**
   - `include/ac632n/mmio.h` — typed peripheral register definitions.
   - `include/ac632n/rom_api.h` — typed declarations matching `linker/rom_symbols.ld`.
   - `include/tk5/ram_layout.h` & domain struct headers — typed structs for core contexts (`tk5_sleep_ctx_t`, `tk5_measure_ctx_t`, `tk5_wear_ctx_t`, `tk5_ota_ctx_t`, `tk5_fatfs_ctx_t`, `tk5_ycbt_frame_t`, etc.) replacing raw `*(uint8_t *)(base + 0xEB)` pointer arithmetic.
2. **Target `src/` module layout** (compiled translation units replacing unlinked `src/ycbt/*_fw.c` drafts):
   - `src/boot/` — entry/bring-up, `misc_task`, `bphr_task`, `gs_task`, event & soft-timer loops
   - `src/ycbt/` — CRC16, framing, RX dispatch, `deviceInfo`, `setTime`, `GetDeviceLog`, history, stream pump
   - `src/ble/` — GATT/ATT tables, `ADVT` / `CUS_ADVT`, `btctrler` glue
   - `src/ota/` — RCSP `E1` auth, RCSP OTA data plane, E5/E6 handling
   - `src/sensors/` — PPG/measure (`0x032F`), HR/SpO2 monitors, live TX (`0x06xx`), IMU/wear, I2C, ADC
   - `src/sleep/` — sleep event jump table, form tags (`F1`–`F4`), nap (`F5`), algo registry, sleep-stage FSM
   - `src/power/` — battery fuel gauge (LUT + EMA), charge state, LED PWM, soft-off, delay
   - `src/storage/` — FatFS wrapper, `USERLOG` ring buffer, flash directory
   - `src/sdk/` — JieLi runtime / SDK glue
3. **Three-layer verification harness:**
   - **Host unit & sanitizer suite (every PR):** compile pure-logic C modules natively (`gcc`/`clang -fsanitize=address,undefined`) and test parity vectors (CRC16, YCBT framing, `deviceInfo`, battery LUT/EMA, sleep form packing, `USERLOG` rotation, RCSP `E1` auth).
   - **Cross-build & binary-invariant suite (every PR):** `clang -target q32s -Wall -Wextra` build, `0` undefined symbols, ROM-pinned RAM address assertions, flash budget assertion, app-FS + UFW CRC verification.
   - **Scripted hardware smoke suite (per milestone flash):** repeatable BLE test run checking `0x0200` `deviceInfo`, `0x0100` `setTime`, `0x0208` `GetDeviceLog`, history sync (`0x05xx`), worn live PPG (`0x032F` HR/BP/SpO2), wear detection, and OTA round-trip.

### Exit Gate

- Host unit tests, cross-compile CI checks, and hardware smoke script are green on the Phase 1 baseline before Slice 3.1 starts.

---

## Phase 3 — Incremental C Lift: TK5 Product & CFW Subsystems

**Goal:** Replace all TK5 product assembly with compiled, readable C one domain slice at a time, promoting and completing the existing `src/ycbt/` research drafts into real compiled code and deleting the corresponding `.s` units as each slice passes hardware verification.

### Slice Order (High CFW Value & Lowest Recovery Risk First)

1. **Slice 3.1–3.6 — Full Function Dissolution (`src/`)** — **Done (1,932 / 1,932 functions = 100.00% compiled native C)**
   - Every single code translation unit across `.text1` (`tu00`–`tu17`), `.text2` (`tu00`–`tu03`), and RAM-resident `.data_code` (`tu00`–`tu01`) is 100% dissolved into warning-clean C11 modules (`-std=c11 -Werror -Wall -Wextra`, zero 64-bit libgcc helpers), including the hand-lifted sleep-stage FSM (`src/sleep/sleep_fsm.c`, retiring the legacy Ghidra poison skip permanently).
   - Compiled `app.bin` size: **286,648 B** (4,984 B smaller than stock 1.20's 291,632 B; 6,952 B headroom under `MAX_APP_SIZE = 293,600 B`).
   - Binary cave patcher retired from default release path (`CONFIG_TK5_MIDSLEEP_USERLOG=1` compiled directly in C).
   - Legacy detailed per-slice log preserved in git history (`PR #9`).
   - Lift `crc16`, `frame`, `rx_dispatch`, `deviceinfo`, `settime`, `getdevicelog`, and `userlog`.
   - **Done so far:**
     - `crc16.c` stock ABI `fn_01e092f0` / `fn_01e09324` hybrid `REPLACE_*` (tests green).
     - `frame.c` stock TX ABI `fn_01e0f07c` hybrid `REPLACE_*` (alloc + CRC + queue; tests green).
     - `midsleep_userlog.c` + asm `.L_01e1179c` / `CONFIG_TK5_FW_MINOR` ifdefs; `ci_build_release_ufw.py --from-reloc` builds mid-sleep CFW without cave bytes.
     - Host-safe `settime.c` / `getdevicelog.c` + ASan unit coverage.
   - **Done (tip path):** default `ci_build_release_ufw.py` uses `--from-reloc` with mid-sleep + crc/frame/fuel + `userlog_geom` (`fn_01e343ac` / `fn_01e023ae` / `fn_01e040ae` / `fn_01e352e4` trampoline→asm `fn_01e35084` / `fn_01e34f22` buf-put) + charge flag `fn_01e09590`/`tk5_charge_flag` + word mirror `fn_01e00abc`/`tk5_pwr_word_mirror_00abc` + history mask `fn_01e0f01c`/`fn_01e0f068` + u8 quot `fn_01e44612`/`tk5_fuel_u8_quot_loop_4612` + word-pair `fn_01e41a9a` + slot-stores `fn_01e42710`/`fn_01e2cd1e`/`fn_01e31ba0` + TRNG fill `fn_01e1584c` + obj-link `fn_01e2d414`/`tk5_obj_half_probe_arm` + cond-store `fn_01e069b4` + live LE `fn_01e0f898`/`fn_01e0f8a8` + LED/settime `fn_01e05d82`/`fn_01e09c84`/`fn_01e04d88`/`fn_01e0cbfa`/`fn_01e03782`/`fn_01e0387a`/`fn_01e158ce` + pack/store `fn_01e0684c`/`fn_01e04396`/`fn_01e11dc8`/`fn_01e16690`/`fn_01e182dc` + wear/algo `fn_01e24bf8`/`fn_01e3ca18`/`fn_01e3caf6`/`fn_01e3c904`/`fn_01e2c2ec`/`fn_01e33b9c`/`fn_01e40b34`/`fn_01e153a0`/`fn_01e21bbc`/`fn_01e05e86`/`fn_01e1024c`/`fn_01e00cc8`/`fn_01e15e8c`/`fn_01e33b00`/`fn_01e0a33e`/`fn_01e09204`/`fn_01e3a5f8`/`fn_01e35576`/`fn_01e44926`/`fn_01e068be`/`fn_01e08106`/`fn_01e00b8e`/`fn_01e01d62`/`fn_01e01d64`/`fn_01e01d66`/`fn_01e01d90`/`fn_01e01d92`/`fn_01e0362a`/`fn_01e0c4fe`/`fn_01e0e4f6`/`fn_01e11df8`/`fn_01e11dfa`/`fn_01e122a4`/`fn_01e123d2`/`fn_01e123d4`/`fn_01e26cc0`/`fn_01e2f570`/`fn_01e2f604`/`fn_01e33922`/`fn_01e33b7e`/`fn_01e3cd18`/`fn_01e40dd4`/`fn_01e426f6` + return-imm (no short-goto) `fn_01e00434`/`fn_01e00b76`/`fn_01e00b7a`/`fn_01e015ba`/`fn_01e015ca`/`fn_01e07c58`/`fn_01e07c5c`/`fn_01e092dc`/`fn_01e092e0`/`fn_01e095d2`/`fn_01e0cbde`/`fn_01e0cbe2`/`fn_01e0e4c0`/`fn_01e0e4c4`/`fn_01e12ae0`/`fn_01e12b4c`/`fn_01e12fb6`/`fn_01e21f7e` + return-reg `fn_01e00d30`/`fn_01e2f40e`/`fn_01e410ba`/`fn_01e42706`/`fn_01e41ab2`/`fn_01e41abe`/`fn_01e0c4ee`/`fn_01e0a56e`/`fn_01e015ce`/`fn_01e185b8`/`fn_01e092b8`/`fn_01e13e62`/`fn_01e02f82`/`fn_01e13e56`/`fn_01e0443a`/`fn_01e069a8`/`fn_01e092e4` + large-imm `fn_01e2a7dc`/`fn_01e34540` + carved deviceInfo `fn_01e10cea` REPLACE TUs (app **292984**, headroom **616** after alias shrink + return-reg/`thin_closed` including prior batch + `fn_01e1753e`/`fn_01e1bddc`/`fn_01e1dac6`/`fn_01e26e9e`/`fn_01e2703a` + softfloat/pack `fn_01e2a97a`/`fn_01e2a982`/`fn_01e2a98a`/`fn_01e2bfc4`/`fn_01e2c5b6` + store/flag `fn_01e2c5c6`/`fn_01e2c738`/`fn_01e2cab4`/`fn_01e2cae2`/`fn_01e2cfb2` + halfword/pack `fn_01e2e4e0`/`fn_01e2e4f6`/`fn_01e2e9aa`/`fn_01e2e9bc`/`fn_01e2e9ce`/`fn_01e2ea54`/`fn_01e2eb08`/`fn_01e2ec28`/`fn_01e2f4be`/`fn_01e2f4d0`/`fn_01e2f6cc`/`fn_01e2f874` + medium pack/RMW `fn_01e0437e`/`fn_01e2ca9c`/`fn_01e2eaf0`/`fn_01e2fafc`/`fn_01e2fb18`/`fn_01e2c8dc`/`fn_01e2e68a`/`fn_01e2f992`/`fn_01e3e840`/`fn_01e10228`/`fn_01e0a640`/`fn_01e2cce4`/`fn_01e444b8`/`fn_01e0c84c`/`fn_01e0eab6`/`fn_01e44126`/`fn_01e2c208`/`fn_01e01020`/`fn_01e02e9c`/`fn_01e2cf44`/`fn_01e2ceac`/`fn_01e2bfd2`/`fn_01e2bfee`/`fn_01e2b06c`/`fn_01e03126`/`fn_01e03148`/`fn_01e3a614`/`fn_01e13e8a`/`fn_01e0209e`/`fn_01e300ec`/`fn_01e43faa`/`fn_01e327ac`/`fn_01e34d48`/`fn_01e34e12`/`fn_01e3ceee`/`fn_01e2faea`/`fn_01e3cb7a`/`fn_01e426f8`/`fn_01e2fad6`/`fn_01e34d6a`/`fn_01e34d78`/`fn_01e3fd84`/`fn_01e2fb60`/`fn_01e00304`/`fn_01e32ca8`/`fn_01e2c590`/`fn_01e11dfc`/`fn_01e2c8fc`/`fn_01e3ab24`/`fn_01e3fd54`/`fn_01e2c5d6`/`fn_01e426aa`/`fn_01e00c9a`/`fn_01e3d2c0`/`fn_01e17ea4`/`fn_01e21f82`/`fn_01e2a9d2`/`fn_01e34eee`/`fn_01e32314`/`fn_01e21f10`/`fn_01e147ee`/`fn_01e04474`/`fn_01e240d0`/`fn_01e079f0`/`fn_01e01e18`/`fn_01e3402e`/`fn_01e09cf6`/`fn_01e2c940`/`fn_01e09b0c`/`fn_01e3e2ea`/`fn_01e427f0`/`fn_01e01040`/`fn_01e09bb0`/`fn_01e09b90`/`fn_01e1be04`/`fn_01e1bde4`/`fn_01e26d18`/`fn_01e17546`/`fn_01e09c90`/`fn_01e42ea0`/`fn_01e1be24`/`fn_01e300aa`/`fn_01e26d3a`/`fn_01e146e2`/`fn_01e148f6`/`fn_01e34f40`/`fn_01e09b82`/`fn_01e080a0`/`fn_01e080b0`/`fn_01e0959e`/`fn_01e14834`/`fn_01e2c00e`/`fn_01e3100a`/`fn_01e31b56`/`fn_01e30fe8`/`fn_01e31024`/`fn_01e2ec3a`/`fn_01e2c73e`/`fn_01e31bfa`/`fn_01e34fd0`/`fn_01e014cc`/`fn_01e2c6f6`; cave packer only via `--legacy-cave-intent`).
   - **Immediate remaining:** tip headroom **1520** @ app **292080** (`MAX_APP_SIZE` 293600) after tip-shrink aliases + `tk5_u32x2`/`fn_01e2b926` scalar `uint64_t` `r0:r1` ABI fix (−196 B) + IEEE64/math/DSP/TU-dissolution wave (−1092 B; **16 TUs 100% C: `tu01`–`tu10`, `tu13` [`src/sdk/heap_cbuf.c` + `src/sdk/lowpower.c`], `tu14`, `tu15` [`src/sdk/vfs.c`], `tu16` [`src/sdk/device.c`], `tu17`, `text2_tu02`**) + thin tip REPLACE batch (incl. `src/sdk/heap_cbuf.c` + `src/sdk/lowpower.c` 32 OS heap/IRQ/tick/stack/cbuf/deep-sleep gates + `src/sdk/device.c` 39 device/printf/syscfg/app_core/boot gates + `src/sdk/vfs.c` 32 VFS/SDFile gates + `fn_01e33cc6`/`fn_01e33d70`/`fn_01e33d86`/`fn_01e33df0`/`fn_01e33fa2`/`fn_01e33faa`/`fn_01e34080`/`fn_01e340c6`/`fn_01e34140`/`fn_01e34146`/`fn_01e34166` + `fn_01e2baae`/`fn_01e35cc2`/`fn_01e35d8a`/`fn_01e42baa`/`fn_01e42c0c`/`fn_01e42c1c`/`fn_01e42c32`/`fn_01e42c56`/`fn_01e15452`/`fn_01e15bd8` + `fn_01e2927c`/`fn_01e29b40` + `fn_01e27d7a`/`fn_01e28a66` + `fn_01e27050`/`fn_01e26eae`/`fn_01e27330`/`fn_01e273b6`/`fn_01e19b42` + `fn_01e280d8`/`fn_01e27414`/`fn_01e28126`/`fn_01e28a5a` + `fn_01e276d4`/`fn_01e2740c`/`fn_01e277b0`/`fn_01e27ce6` + `fn_01e2a3a2` + `fn_01e2a898`/`fn_01e2a926`/`fn_01e2a93a`/`fn_01e2a956`/`fn_01e28e5e`/`fn_01e27418`/`fn_01e28f94`/`fn_01e28faa`/`fn_01e28fce`/`fn_01e2a23c` + `fn_01e2b094`/`fn_01e2b356`/`fn_01e2b390` + `fn_01e2a9fe`/`fn_01e2acac`/`fn_01e2acc0` + `fn_01e2b68a`/`fn_01e2b8cc`/`fn_01e2fd74` + `fn_01e33c9e`/`fn_01e33cc2`/`fn_01e2fc3c`/`fn_01e19e6c`/`fn_01e19e96`/`fn_01e35c3a`/`fn_01e35c6c`/`fn_01e2fc96` + `fn_01e2ae76`/`fn_01e2b662`/`fn_01e2acd4`/`fn_01e2b396`/`fn_01e2b8fa`/`fn_01e2bd58`/`fn_01e2bd7e`/`fn_01e2b5c8`/`fn_01e2b5fc`/`fn_01e2bcca`/`fn_01e2b538`/`fn_01e2bdd8`/`fn_01e26f3a`/`fn_01e2a88e`/`fn_01e2a972`/`fn_01e2ba9e` + `fn_01e240d0`/`fn_01e079f0`/`fn_01e01e18`/`fn_01e3402e`/`fn_01e09cf6`/`fn_01e2c940`/`fn_01e09b0c`/`fn_01e3e2ea`/`fn_01e427f0`/`fn_01e01040`/`fn_01e09bb0`/`fn_01e09b90`/`fn_01e1be04`/`fn_01e1bde4`/`fn_01e26d18`/`fn_01e17546`/`fn_01e09c90`/`fn_01e42ea0`/`fn_01e1be24`/`fn_01e300aa`/`fn_01e26d3a`/`fn_01e146e2`/`fn_01e148f6`/`fn_01e34f40`/`fn_01e09b82`/`fn_01e080a0`/`fn_01e080b0`/`fn_01e0959e`/`fn_01e14834`/`fn_01e2c00e`/`fn_01e3100a`/`fn_01e31b56`/`fn_01e30fe8`/`fn_01e31024`/`fn_01e2ec3a`/`fn_01e2c73e`/`fn_01e31bfa`/`fn_01e34fd0`/`fn_01e014cc`/`fn_01e2c6f6`/`fn_01e03924`/`fn_01e03a9e`/`fn_01e079d8`/`fn_01e41a22`/`fn_01e07a3c`/`fn_01e41a3e`/`fn_01e44290`/`fn_01e442a0`/`fn_01e04c64`/`fn_01e09d0a`/`fn_01e0c4ea`/`fn_01e2d420`/`fn_01e2c2fe`/`fn_01e2f0e4`/`fn_01e3d304`/`fn_01e3aa5a`/`fn_01e091c4`/`fn_01e0ed06`/`fn_01e0a578`/`fn_01e00438`/`fn_01e182ec`/`fn_01e18318`/`fn_01e03c38`/`fn_01e03c42`/`fn_01e2cac4`/`fn_01e2cad0`/`fn_01e2b926`/`fn_01e2cad8`/`fn_01e2cd08`/`fn_01e21bce`/`fn_01e33bae`/`fn_01e2fb36`/`fn_01e2fb48`/`fn_01e2bd84`/`fn_01e0cbd2`/`fn_01e2b602`/`fn_01e2aff2`/`fn_01e2b032`/`fn_01e2b08c`/`fn_01e2b08e`/`fn_01e2b090`/`fn_01e2b092`/`fn_01e03c56`/`fn_01e2bd22`/`fn_01e2b57c`/`fn_01e2a99e`/`fn_01e1f2ba`/`fn_01e2acfc`/`fn_01e2ad04`/`fn_01e27166`/`fn_01e05ae4`/`fn_01e2ae9c`/`fn_01e2af24`/`fn_01e03d44`/`fn_01e03e54`/`fn_01e2b95c`/`fn_01e2ba9a`/`fn_01e2babe`/`fn_01e2bcb6`/`fn_01e12fe8`/`fn_01e2fc0a`/`fn_01e2ffd0`/`fn_01e3000a`). Continue thin tip REPLACE; further reclaim still available by gating tip-dead host APIs. Do **not** REPLACE whole `fn_01e10ab8` / `fn_01e041a0` yet; delete cave packer once Release has shipped a reloc tip.
2. **Slice 3.2 — Power, Battery & Low-Level Peripherals (`src/power/`, `src/sensors/adc.c`, `src/sensors/i2c.c`)**
   - Lift ADC sampling/VBAT ratio, fuel gauge LUT/EMA/hysteresis, charge detection, LED PWM wrapper, delay/soft-timers, and power/soft-off events.
   - **Done so far:** `fuel_lut.c` stock ABI `fn_01e0774a` / `fn_01e075ea` / `fn_01e0779a` / `fn_01e09590` hybrid `REPLACE_*` (tests green). Host-safe LUT/EMA/hysteresis/scaled_level + `pct_in_range` / `charge_from_status` / `u8_quot_loop` / `minmax_track_step`; `delay.c` coarse/fine + minmax. Host-only `src/sensors/adc.c` / `i2c.c` / `led.c` (`tk5_adc_*`, `tk5_i2c_*_addr`, `tk5_led_evt_name` + measure/wear inline coverage) + ASan host suite — no tip-wire (app at `MAX_APP_SIZE`). `fn_01e077b6` / `fn_01e07922` stay asm (stateful). deviceInfo leaf carved as `fn_01e10cea` (demux stays).
3. **Slice 3.3 — Sensors, PPG & Live Streaming (`src/sensors/`)**
   - Lift `measure` (`0x032F`) arm/run/stop state machine, HR & SpO2 periodic monitors, live TX (`0x06xx` HR/BP/SpO2/HRV/stress), and IMU wear gating.
   - **Done so far (host-only):** `measure.c` / `wear.c` + `live.c` (`tk5_live_ftype_name` / `tk5_live_hdr_fill` / `tk5_live_hr_ready_to_tx`) + `hrmon.c` (`tk5_hrmon_payload` / `tk5_hrmon_apply_flags` / `tk5_spo2mon_unsupported_status`) + adc `ratio_leaf` / i2c `algo_probe_class`; ASan coverage. No tip REPLACE (flash full).
4. **Slice 3.4 — Storage, FatFS & History (`src/storage/`, `src/ycbt/history.c`)**
   - Lift history slot demux (`SLEEP`, `SPORT`, `BP`, `BODY`), stream pump, flash directory helpers, and FatFS product layer.
   - **Done so far (host-only):** `history.c` (`tk5_stream_*` / `tk5_history_*` / `tk5_orbit_day_total` / `tk5_body_record_count` / `tk5_hist_enable_norm` / `tk5_hist_clear_bit13`) + prior `userlog_geom.c` ASan coverage. No tip REPLACE (flash full). FatFS product layer still soft/asm.
5. **Slice 3.5 — Sleep Subsystem & Algorithms (`src/sleep/`)**
   - Lift sleep event jump table, form record writers (`F1`–`F4`), nap writer (`F5`), algo registry/descriptors, and **hand-lift the 10-function sleep-FSM cluster (`0x1E22A78`–`0x1E23B2E`)** from verified instruction disassembly into a clean C state machine (retiring the legacy Ghidra "poison" skip permanently — Ghidra failed on overlapping/irregular control flow, not the CPU).
   - **Done so far (host-only):** prior `sleep_form.c` (F1–F5 + mid-sleep log) + `algo_reg.c` (`tk5_algo_tick_cache` / evt / enable-disable / slot). Poison sleep-FSM stays asm until tip headroom or dedicated layout. No tip REPLACE (flash full).
6. **Slice 3.6 — BLE, Boot & RCSP OTA (`src/ble/`, `src/boot/`, `src/ota/`)**
   - Lift task bring-up (`misc_task`, `bphr_task`, `gs_task`), GATT/ATT definitions, `ADVT`/`CUS_ADVT`, `btctrler` glue, RCSP `E1` auth, and RCSP OTA data plane.
   - Scheduled last in Phase 3 because regressions here affect BLE connectivity and OTA recovery; prefer testing on a spare ring first.
   - **Done so far (host-only):** prior `rcsp_auth_core.c` + `advt.c` (`tk5_advt_period_ms` / interval / rescan wait / case-prompt). GATT/task bring-up still soft/asm. No tip REPLACE (flash full).

### Per-Slice Definition of Done

- Corresponding `.s` / `.byte` files removed from the build.
- Host unit tests added for slice logic; cross-build warning-clean.
- Flashed and verified on hardware with the Phase 2 smoke suite (plus overnight sleep verification for Slice 3.5).

---

## Phase 4 — Remaining SDK, FatFS Internals, DSP & Glue Lift (100% Native C)

**Goal:** Eliminate every remaining assembly unit in `app.bin` (unlisted Phase-0 functions, math/DSP helpers, JieLi SDK/RTOS glue, FatFS internals, compiler/runtime helpers).

### Deliverables

- Lift or cleanly integrate upstream-matched C sources for all remaining non-product units inside `app.bin`.
- Remove legacy Gate A scaffolding (`asm/`, `q32s-out/matching/`, `tools/stitch_from_asm.py`, `src/stubs/rom_weak.c`, `src/link/smoke_*.c`).
- Run a repo-wide readability & hygiene audit:
  - `0` `.byte` wrappers or inline-asm function bodies (only standard `crt0.s` / CPU-required low-level intrinsics if needed).
  - `0` `FUN_01eXXXXX` symbols in `src/` or `include/`.
  - `0` undocumented raw hex RAM casts (`uintptr_t` only inside `include/ac632n/mmio.h` and `rom_api.h` / linker-pinned ROM slots).

### Exit Gate

- **Done (CI verified):** `app.bin` builds 100% from readable C (`56` firmware code TUs + `5` `src/data/*.c` data/table TUs + minimal `src/boot/crt0.S`, zero `asm/reloc/*.S` linked) at **286,588 B** (CFW 1.23) and **286,540 B** (Stock-1.20 parity), passes shifted-VA (`+16 B`) relocation, zero undefined symbols, zero `.byte` C wrappers, zero `FUN_01e*` in `src/` or `include/`, and legacy Gate A scaffolding (`asm/*.s`, `q32s-out/matching/*.c`, `tools/stitch_from_asm.py`, `src/stubs/`, `src/link/`, `src/ycbt/*_fw.*`) removed (`tests/test_phase4_pure_c_hygiene.py`).

---

## Phase 5 — Template-Free Packaging & Extensible CFW Platform

**Goal:** Make `tk5-cfw` a self-contained, pleasant C firmware repo where new CFW features are normal PRs and CI builds release `.ufw` images without decrypting a prior `app.bin`.

### Deliverables

1. **Direct UFW packer (`tools/pack_ufw.py`):**
   - Builds `flash.bin` from `uboot` (BYO/immutable vendor blob) + generated app-FS directory + freshly compiled `app.bin` + generated `cfg_tool.bin`, SFC-encrypts, and seals the CDN-shaped `.ufw` with `ota.bin` + container metadata.
   - Removes the dependency on pulling a prior release `.ufw` just to recover stock `app.bin` bytes.
2. **Feature-flag CFW configuration:**
   - Clean config file / build options (e.g., `CONFIG_TK5_MIDSLEEP_USERLOG`, `CONFIG_TK5_FW_MAJOR` / `MINOR`, future features) supporting both a pure stock-1.20 parity target and custom CFW releases from the same C tree.
3. **Optional deterministic emulation harness:**
   - Evaluate a lightweight `q32s` instruction harness (or host-compiled simulation driver) for deterministic CI testing of complex stateful modules like the sleep FSM and PPG state machine.
4. **Updated contributor docs:**
   - Add `docs/ARCHITECTURE.md` (memory map, task model, YCBT/RCSP protocols, module guide) and update `docs/BUILD.md` and `README.md` for normal C development workflows.

### Exit Gate

- **Done (CI verified):** Contributors build pure-C firmware via declarative profiles (`config/cfw_profiles.json` + `tools/build_app_elf.py --profile`), run host ASan/UBSan unit & stateful sleep/PPG/fuel-gauge simulations (`tests/c/test_sleep_ppg_sim.c`) plus full `q32s` cross-build invariants, and pack verified CDN-shaped `.ufw` releases directly from BYO vendor blobs with zero stock `app.bin` extraction (`tools/pack_ufw.py`, `scripts/ci_build_release_ufw.py --blobs-dir`, `tests/test_phase5_pack_ufw.py`). Contributor docs published in `docs/ARCHITECTURE.md`, `docs/BUILD.md`, and `README.md`.

---

## Phase 6 — Pre-Flash ABI Safety, Unified Host/FW Build, Readable C & Hardware Parity

**Goal:** Close every pre-flash correctness gap discovered after Phase 5, eliminate host/firmware split-brain, refactor core product C into human-readable domain code, and gate first-flash hardware verification on a spare TK5 ring.

### Completed (CI verified)

1. **Release version propagation (`scripts/ci_build_release_ufw.py`, `config/cfw_profiles.json`):**
   - `--version X.Y` now drives `CONFIG_TK5_FW_MAJOR=X` and `CONFIG_TK5_FW_MINOR=Y` across `deviceInfo` (`0x0200`), `USERLOG` boot banner (`src/storage/userlog_fs.c`), and YCBT version queries (`src/ycbt/ycbt_cmd_sys.c`).
2. **Pre-flash q32s ABI & binary safety gate (`tests/test_phase6_abi_safety.py`):**
   - Enforces exact 8 RTI functions (`fn_01e00402`, `fn_01e123f0`, `fn_01e129c4`, `fn_01e3ec7e`, `fn_01e3f47a`, `fn_0200578c`, `fn_020057fc`, `_ota_reboot_trampoline` with `reti = 0x106060`), `{psr, rets, reti}` prologue/epilogue on XIP ISRs, `cli`/`sti` on RAM ISRs.
   - Enforces zero unintended libgcc 64-bit/soft-float calls, safe task/ISR stack ceilings (`<= 1024 B` / `<= 64 B`), zero struct-by-value `sret` returns on global `fn_*`/`tk5_*` functions, all 79 `.data_code` functions inside `[0x02005640, 0x02007020)`, intact `D2AC` footer, and zero cross-TU missing-argument direct calls (fixing 5 real pre-flash `r0`/`r2` register-carryover call bugs in `ycbt_rx_cmd.c`, `ycbt_misc_task.c`, `btstack_ble_gap.c`, and `board_adc_pwr.c`).
3. **Host/firmware unification (zero split-brain):**
   - Linked 9 host-tested pure-logic C modules (`settime.c`, `delay.c`, `adc.c`, `measure.c`, `wear.c`, `live.c`, `hrmon.c`, `sleep_form.c`, `rcsp_auth_core.c`) directly into the pure-C firmware build (`70` C TUs, `app.bin = 287,908 B`, `5,692 B` flash headroom) and wired firmware entry points to call them (verified by ELF call-graph assertions).
   - Fixed a critical pre-flash sleep-storage bug in `src/storage/userlog_fs.c` where sleep-form records used `0x55AA55AA` instead of stock 1.20's `TK5_SLEEP_FORM_MAGIC` (`0x55AA1234`).
4. **Readable C refactor & hygiene ratchet:**
   - Added `include/tk5/fw_api.h` (zero-overhead `tk5_*` domain aliases and YCBT command/sub/status constants), `_Static_assert`-verified `tk5_sleep_ram_ctx_t` in `src/storage/userlog_fs.c`, named root/slp offsets and IEEE-754 float constants in `src/sleep/sleep_fsm.c`, inlined clean `ro_01e3*` string literals across product modules, and pruned 187 unused exclusive string definitions from `src/data/rodata_tables.c`.
5. **First-flash hardware verification & rollback runbook:**
   - Documented in `docs/FLASH.md` (preflight, dual-pass flash, `tools/hw_smoke_suite.py --expect-fw 1.24`, and rollback).

### Remaining (Hardware-Gated)

- **Live spare-ring flash & overnight parity verification:** Requires explicit user opt-in with exact spare ring MAC + UFW path before running `ae00_ota_client.py upgrade --i-confirm-flash`, followed by `tools/hw_smoke_suite.py` and an overnight sleep/USERLOG verification pass.
