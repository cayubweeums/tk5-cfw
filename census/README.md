# Phase 0 Binary Census & ABI Discovery (Stock TK5 1.20 `app.bin`)

Machine-verified `100%` byte map (`291,632 / 291,632 B`), canonical function table, legacy `units.json` reconciliation, mask-ROM ABI, RAM ownership table, and MMIO map for stock TK5 v1.20 `app.bin` (SHA-256 `428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56`).

Verify locally (zero vendor binaries required):

```bash
python3 tools/verify_phase0_census.py
```

Regenerate from a local decrypted stock `app.bin`, JieLi `q32s` toolchain, and BD19 `rom.lst`:

```bash
python3 tools/generate_phase0_census.py \
  --app-bin /path/to/app.bin \
  --q32s-bin /path/to/jieli-toolchain/prefix/q32s/bin \
  --rom-lst /path/to/fw-AC63_BT_SDK/cpu/bd19/tools/rom.lst
```

---

## 1. Exact `app.bin` Layout (`0x1E00120`–`0x1E47450`, `291,632 B`)

Proven directly from `_start` (`0x1E00120`) and full `q32s` disassembly (`0` unknown instructions across all executable sections):

| Section | Flash LMA | Runtime VMA | Size (B) | Contents |
|---|---|---|---:|---|
| `.text.startup` | `0x1E00120..0x1E0025C` | `0x01E00120` | `316` | `_start` (`crt0` copy/zero/bring-up) + `_ota_reboot_trampoline` (`0x1E001D0`, `rti` → `0x00106060`) |
| `.text1` | `0x1E0025C..0x1E35DAA` | `0x01E0025C` | `219,982` | `1,552` canonical functions, `82` inline `tbb`/`tbh` jump tables, `3` embedded `.rodata` islands |
| `pad_text1` | `0x1E35DAA..0x1E35DAC` | `0x01E035DAA` | `2` | Zero alignment pad (`0x00 0x00`) |
| `.rodata` | `0x1E35DAC..0x1E3A5F8` | `0x01E35DAC` | `18,508` | `sdfile` VFS ops, initcall tables, device/event/low-power tables, string pool, DSP/GATT/BTCTRLER tables |
| `.text2` | `0x1E3A5F8..0x1E44B1A` | `0x01E3A5F8` | `42,274` | `301` canonical functions (BT controller, crypto, OTA, clock/power), `17` jump tables, `6` embedded `.rodata` islands |
| `pad_text2` | `0x1E44B1A..0x1E44B1C` | `0x01E44B1A` | `2` | Zero alignment pad (`0x00 0x00`) |
| `.data` | `0x1E44B1C..0x1E45A7C` | `0x00000840` | `3,936` | Initialized RAM globals copied by `_start` |
| `.data_code` | `0x1E45A7C..0x1E4743C` | `0x02005640` | `6,592` | RAM-resident fast/SFC/IRQ code (`79` canonical functions, `1` `tbh` jump table at `0x02005AB8`, copied to RAM `0x5640`) |
| `data_code_footer` | `0x1E4743C..0x1E47450` | `0x02007000` | `20` | `D2AC` metadata trailer |
| **Total** | **`0x1E00120..0x1E47450`** | — | **`291,632`** | **`2,163` disjoint regions (`100.0%` coverage, `0` gaps, `0` overlaps)** |

### Legacy `units.json` Reconciliation (`census/units_reconciliation.json`)

All `1,349` entries and all `54` overlapping unit pairs in `q32s-out/matching/units.json` are resolved:
- **`986`** match canonical function entries (`canonical_match`).
- **`358`** were Ghidra mid-function splits / switch-case arms (`merged_into_parent`), including the sleep-FSM cluster (`0x1E22A78`–`0x1E23B2E`) which sits inside a single `7,146 B` canonical function (`0x1E22000..0x1E23BEA`).
- **`3`** landed inside jump tables or embedded `.rodata` (`inside_embedded_data_or_jtbl`).
- **`1`** (`FUN_01e39bf0`) was a false positive inside `.rodata` (`rodata_false_positive`).
- **`1`** (`0x1E31B46`) is a fall-through secondary entry (`alternate_entry`).
- All `9` multi-KB inter-unit gaps from `docs/ROADMAP.md` are fully recovered (either as canonical functions or as the missing tail of a truncated parent function such as `0x1E1E530..0x1E1F0B6`).

---

## 2. Mask-ROM External ABI (`linker/rom_symbols.ld`, `include/ac632n/rom_api.h`)

Every out-of-image call/jump target in `app.bin` resolves cleanly against BD19 `rom.lst` (`0` unmapped targets):
- **`46 / 154`** BD19 `__stub_*` vectors (`0x02106D98..0x02106F38`) are called by `app.bin` (IRQ control, FreeRTOS `os_*` wrapper, `pmalloc`/`vmalloc`, libc `mem*`/`str*`, `sfc_resume`/`sfc_drop_cache`, `mask_init`).
- **`1`** ROM entry constant (`rom_main_entry = 0x00106060`, BD19 `main + 4` skipping `osc_clk_init`) is used by `_ota_reboot_trampoline` (`0x1E001D0`) to re-enter the mask-ROM bootloader for OTA.
- **`1`** guarded undefined weak hook (`0x1E2E46A: call 0x02000000`, guarded by `if (r12 == 0)`) inside JieLi `btstack`.

---

## 3. RAM Ownership Table (`census/ram_map.json`)

Full `64 KiB` AC632N internal SRAM (`0x0000..0x10000`) partitioned from `_start` and reachable BD19 `rom.lst` symbols:

| SRAM Range | Size (B) | Segment | Ownership | Relocatable? | Basis |
|---|---:|---|---|---|---|
| `0x0000..0x0800` | `2,048` | `rom_low_vectors_scratch` | **ROM-pinned** | No | Hardware vectors & mask-ROM cold-boot scratch |
| `0x0800..0x0840` | `64` | `uboot_boot_info` | **ROM/uboot-pinned** | No | Populated by `_start -> sub_01e35c70` from `uboot` handoff |
| `0x0840..0x17A0` | `3,936` | `app_data` | **App-owned** | **Yes** | Copied by `_start` from LMA `0x1E44B1C`; `0` ROM refs |
| `0x17A0..0x1FC0` | `2,080` | `app_boot_stack` | **App-owned** | **Yes** | `_start` sets `sp = ssp = 0x1FB0` |
| `0x1FC0..0x5640` | `13,952` | `app_bss1` | **App-owned** | **Yes** | Zeroed by `_start` (`0x1FC0..0x5630`); `0` ROM refs |
| `0x5640..0x7020` | `6,624` | `app_data_code` | **App-owned** | **Yes** | Copied by `_start` from LMA `0x1E45A7C` (exec `0x02005640`) |
| `0x7020..0xBB00` | `19,168` | `app_bss2` | **App-owned** | **Yes** | Zeroed by `_start`; `0` ROM refs |
| `0xBB00..0xFC00` | `16,640` | `app_heap_vmm_bt_pool` | **App-owned** | **Yes** | Dynamic `pmalloc`/`vmm`/FreeRTOS heap & BT pool |
| `0xFC00..0x10000` | `1,024` | `rom_runtime_sram` | **ROM-pinned** | No | `37` mask-ROM runtime symbols (`the_debug_isr_stack..v_mems`) + `0xFC04` clock |

**Key Phase 1 unlock:** Previously-named product RAM slots (`0x0A78`, `0x3B04..0x3EDE`, `0x4504`, `0x4AF8`, `0x4B44`, `0x4B4C`, `0x4B50`) all reside inside `app_data` / `app_bss1` with zero silicon-ROM references and are **freely relocatable** once symbolized.

---

## 4. MMIO Register Census (`census/mmio_map.json`)

`102` dereferenced MMIO registers across `38` 256-byte peripheral pages (`0x1A0000..0x1F3FFF`), dominated by BT/RF baseband (`0x1A1800`, `0x1A1F00`, `0x1A0F00`), GPIO/system (`0x1E5300`, `0x1E5000`, `0x1E1900`), SFC/cache (`0x1E1C00`, `0x1F0200`), and timers/power (`0x1C8000`, `0x1CFC00`, `0x1BE000`).

---

## 5. SDK vs OEM Boundary Inventory & Lift Strategy

| Owner | Functions | Code Bytes | Domains & Recommended Strategy |
|---|---:|---:|---|
| `sdk_startup` | `2` | `316` | `crt0` (`_start`, `_ota_reboot_trampoline`) — write directly in `asm`/`C` using Phase 1 linker symbols |
| `tk5_oem` | `1,039` | `163,298` | `tk5_board_power_ota`, `tk5_ycbt_userlog_fs`, `tk5_ppg_measure_time`, `tk5_ycbt_history_live`, `tk5_tasks_ble_glue`, `tk5_algo_hrm_hrv`, `tk5_imu_sleep_spo2` — **lift directly from `app.bin` to native C** (Phase 3 slices 1–5) |
| `jieli_sdk` | `893` | `103,710` | **Match against public `fw-AC63_BT_SDK` sources/headers first**, lifting residuals from `app.bin`: `jieli_sdk_system_vfs` (sys_event/timer/sdfile), `jieli_sdk_btstack_fatfs` (FatFS + btstack glue), `jieli_sdk_ota` (RCSP/dual-bank update), `jieli_sdk_clock_power` (`data_code` + low-power), `jieli_sdk_btctrler` / `jieli_sdk_crypto` (lift from `app.bin` where SDK ships prebuilt `.a`), `libgcc_softfloat_dsp` (replace with JieLi `q32s` compiler-rt/libgcc) |
