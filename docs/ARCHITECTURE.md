# TK5 CFW Architecture Guide (JieLi AC632N / `q32s`)

This document describes the hardware memory map, flash/UFW container layout, RTOS task model, BLE protocols (YCBT & RCSP OTA), and C module organization of `tk5-cfw` — a 100% native, relocatable C11 firmware codebase for the TK5 smart ring.

---

## 1. SoC & Memory Map (AC632N / `q32s`)

The TK5 ring runs on a JieLi **AC632N** Bluetooth LE SoC featuring the 32-bit `q32s` RISC core, 64 KB SRAM, external SPI flash mapped via the SFC (SPI Flash Controller) with on-the-fly XOR cipher, and an on-chip mask ROM containing RTOS/stdlib/crypto primitives.

### Flash Load Image (`app.bin`, Base `0x01E00120`)

Linked by [`linker/ac632n_app.ld`](../linker/ac632n_app.ld) against [`linker/rom_symbols.ld`](../linker/rom_symbols.ld):

| Section | VMA | LMA | Role |
| --- | --- | --- | --- |
| `.text.startup` | `0x01E00120` | `0x01E00120` | `_start` + `_ota_reboot_trampoline` (`src/boot/crt0.S`, 316 B) |
| `.text1` | `0x01E0025C+` | flash | All compiled flash-resident C code (`56` firmware TUs, ~255 KB) |
| `.rodata` | after `.text1` | flash | Ordered const tables, GATT/ATT/VFS descriptors, strings, `emb_*` tables (`src/data/rodata_tables.c`, `src/data/emb_tables.c`) |
| `.data` | `0x00000840` | flash | Initialized RAM globals copied by `_start` (`0x0F60` B, `src/data/data_init.c`) |
| `.data_code` | `0x02005640` | flash | RAM-resident OS/SFC/PMU fast code (`src/sdk/os_ram_code.c`, `src/sdk/ram_sfc_pmu.c`) + 20 B `D2AC` footer (`src/data/data_code_footer.c`) |

- **Flash hard limit:** `MAX_APP_SIZE = 293,600 B` (leaves room for 16 B-aligned `cfg_tool.bin`, `EXT_RESERVED`, `p11_code.bin`, and 8 B trailer before `0x4B000`).
- **Pure-C CFW size:** `286,588 B` (`5,044 B` smaller than stock 1.20's `291,632 B`; `7,012 B` free headroom).

### SRAM Layout (64 KB, `0x0000`–`0xFFFF`)

| Range | Size | Owner | Linker Section / Notes |
| --- | --- | --- | --- |
| `0x0000`–`0x07FF` | 2,048 B | Mask ROM | Hardware exception vectors & cold-boot scratch |
| `0x0800`–`0x083F` | 64 B | `uboot` / ROM | Boot handoff info written from `uboot` `r0` at `_start` |
| `0x0840`–`0x179F` | 3,936 B | App `.data` | Initialized globals (`__data_vma_start`..`__data_vma_end`) |
| `0x17A0`–`0x1FBF` | 2,080 B | App boot stack | `.boot_stack` |
| `0x1FC0`–`0x563F` | 13,952 B | App `.bss1` | Zero-initialized globals + ROM-pinned IPC/OTA/YCBT slots (`src/data/bss_layout.c`) |
| `0x5640`–`0x701F` | 6,624 B | App `.data_code` | RAM-executable OS/IRQ/SFC code (aliased at `0x02005640`) |
| `0x7020`–`0xBAFF` | 19,168 B | App `.bss2` | Sensor/DSP/BLE/sleep algorithm buffers (`src/data/bss_layout.c`) |
| `0xBB00`–`0xFBFF` | 16,640 B | Dynamic heap / stacks | OS task stacks and `malloc` arena |
| `0xFC00`–`0xFFFF` | 1,024 B | Mask ROM | High reserved ROM scratch |

### Mask ROM & MMIO Boundaries

- **Mask ROM (`0x020xxxxx`–`0x021xxxxx`):** 47 bound runtime symbols in [`linker/rom_symbols.ld`](../linker/rom_symbols.ld) and typed prototypes in [`include/ac632n/rom_api.h`](../include/ac632n/rom_api.h) (`rom_memcpy`, `rom_strcmp`, `rom_vTickISR`, `rom_os_current_task_rom`, etc.).
- **MMIO (`0x1Axxxx`, `0x1Cxxxx`, `0x1Exxxx`):** Register definitions live in [`include/ac632n/mmio.h`](../include/ac632n/mmio.h) (P33 PMU/charger, P11 low-power domain, SFC/SPI0, SAR ADC, timers, I2C, BLE baseband).

---

## 2. Flash Partition & CDN-Shaped UFW Container

A flashable TK5 `.ufw` (`534,784 B`) is a JieLi encrypted container (`jl_enc_cipher`, key `0xFFFF`) holding 7 entries:

1. **Type 0 — `flash.bin` (`307,200 B` = `0x4B000`):**
   - `0x0000`–`0x1FFF`: Raw unencrypted `uboot` bootloader (`8,192 B`).
   - `0x2000`–`0x205F`: SDFILE app-FS directory (`app_area_head` @ `0x2000`, `app.bin` @ `0x2020`, `cfg_tool.bin` @ `0x2040`), each with JieLi CRC16 header & data checksums.
   - `0x2120`–`app_end`: Compiled `app.bin`.
   - 16-byte aligned `cfg_tool.bin` (`718 B`) followed by chained SDFILE entries `EXT_RESERVED` (`256 B`) + `p11_code.bin` (`4,128 B`).
   - `0x2000`..`chain_end` is encrypted with `jl_sfc_cipher(baseaddr=0x2000, key=0x2F1B)`.
   - Trailing erased `0xFF` bytes + 8-byte raw flash trailer at `0x4AFF8`–`0x4B000`.
2. **Immutable vendor container entries:** `isd_config.ini`, `ota.bin` (`225,028 B` pass-2 BLE OTA loader), `script.ver`, `blimit.bin`, `tail.bin`.

[`tools/pack_ufw.py`](../tools/pack_ufw.py) assembles `flash.bin` and seals `.ufw` directly from BYO vendor blobs + compiled `app.bin`, with zero reliance on any prior stock `app.bin`.

---

## 3. RTOS Task Model & Runtime Flow

`_start` (`src/boot/crt0.S`) saves the `uboot` handoff struct, copies `.data` and `.data_code` from flash to SRAM, zeroes `.bss1` and `.bss2`, and enters the JieLi OS scheduler:

- **`btctrler` / `btstack` (`src/ble/`):** BLE link-layer ISR (`ble_bb_isr.c`), controller command queue (`btctrler_task.c`), HCI/L2CAP/ATT/GATT server (`gatt_server.c`), SMP security (`sm.c`), and custom advertising (`ycbt_adv_meas.c`).
- **`misc_task` (`src/ycbt/ycbt_misc_task.c`, `ycbt_rtc_sched.c`):** RTC 1 Hz tick, battery ADC/fuel gauge (`src/power/fuel_lut.c`), LED/PMU control (`src/board/`), FatFS/USERLOG persistence (`src/storage/`), and periodic monitors.
- **`bphr_task` / `gs_task` (`src/sensors/`, `src/sleep/`):** IMU SC7A2x sampling & wear detection (`imu_sc7a2x.c`), PPG HAL & HR/HRV/SpO2 signal processing (`ppg_hal_drv.c`, `hrm_*.c`, `hrv_fft.c`, `spo2_*.c`), and the sleep-stage FSM (`sleep_fsm.c`).
- **RCSP OTA (`src/ota/`):** AE00/E1 challenge-response auth (`rcsp_ota.c`), E5/E6 pass-1/pass-2 update handoff (`update.c`), and `_ota_reboot_trampoline` in `crt0.S`.

---

## 4. BLE Protocols

### YCBT Protocol (`src/ycbt/`)

Little-endian framed binary protocol over BLE GATT notify/write characteristics:

```
[0] type_hi | [1] type_lo | [2..3] total_len (u16 LE = payload + 6) | [4..N-3] payload | [N-2..N-1] Orbit CRC16 (u16 LE)
```

Key command groups:
- `0x0100` `setTime` — wall-clock sync & day-jump reset gate (`> 3600 s`).
- `0x0200` `deviceInfo` — `'G''C'` magic handshake returning device ID (`0x00A3`), `CONFIG_TK5_FW_MAJOR`/`MINOR`, battery state & `%`.
- `0x0208` `GetDeviceLog` — multi-chunk reader for the 64 B × 128-entry `USERLOG` ring journal.
- `0x032F` `measure` — arm/disarm live HR, BP, SpO2, HRV, and stress streaming (`0x06xx` notifications).
- `0x05xx` `history` — sync and delete `SPORT` (`0x0502`), `SLEEP` (`0x0504`), `HEART` (`0x0506`), `BLOOD` (`0x0508`), `ALL` (`0x0509`), and `BODY` (`0x0533`).
  - When `CONFIG_TK5_MIDSLEEP_USERLOG=1`, `src/ycbt/midsleep_userlog.c` mirrors live sleep stages `2..6` as `"S:%u"` into `USERLOG` during `0x0504` sleep queries.

### RCSP OTA (`src/ota/` & `local-auth/`)

Dual-pass JieLi RCSP OTA over GATT service `AE00`:
- **Pass 1:** App authenticates (`E1`), validates target version/CRC (`E5`/`E6`), writes loader handoff, and jumps via `_ota_reboot_trampoline` into `ota.bin`.
- **Pass 2:** `ota.bin` streams and flashes encrypted `flash.bin` blocks, verifies app-FS directory CRCs (`0x2000`/`0x2020`/`0x2040`), and reboots into the new `app.bin`.

---

## 5. Repository Module Map (`src/` & `include/`)

| Directory | Files | Responsibility |
| --- | --- | --- |
| `src/boot/` | `crt0.S` | Minimal 112-line `_start` + `_ota_reboot_trampoline` |
| `src/board/` | `board_adc_pwr.c`, `board_hal_pmu.c`, `board_sys.c` | AC632N GPIO, ADC, P11/P33 PMU, board bring-up |
| `src/ycbt/` | `crc16.c`, `frame.c`, `deviceinfo.c`, `midsleep_userlog.c`, `ycbt_*.c` (+ host `settime.c`, `getdevicelog.c`) | YCBT framing, RX dispatch, history TX, RTC scheduler, CFW mid-sleep mirror |
| `src/ble/` | `ble_*.c`, `bt_*.c`, `btctrler_task.c`, `btstack_*.c`, `gatt_server.c`, `hci_task.c`, `ll_*.c`, `sm.c` | Full BLE controller, baseband ISR, HCI/L2CAP/GATT/SMP stack |
| `src/ota/` | `rcsp_ota.c`, `update.c` (+ host `rcsp_auth_core.c`) | RCSP OTA data plane & dual-pass handoff |
| `src/sensors/` | `imu_sc7a2x.c`, `ppg_hal_drv.c`, `algo_core.c`, `hrm_*.c`, `hrv_fft.c`, `spo2_*.c` (+ host pure-math libs) | IMU/PPG drivers and HR/HRV/SpO2 DSP pipelines |
| `src/sleep/` | `sleep_fsm.c` (+ host `sleep_form.c`, `algo_reg.c`) | Sleep-stage state machine, 12 B form records (`F1`–`F4`), 8 B wire/Nap (`F5`) segments |
| `src/power/` | `fuel_lut.c` (+ host `delay.c`) | 12-point battery LUT, EMA, directional hysteresis, charge status |
| `src/storage/` | `userlog_fs.c`, `userlog_geom.c` (+ host `history.c`) | FatFS product layer & `USERLOG` ring-buffer persistence |
| `src/sdk/` | `clock.c`, `device.c`, `heap_cbuf.c`, `lowpower.c`, `os_ram_code.c`, `ram_sfc_pmu.c`, `sys_timer.c`, `vfs.c` | JieLi OS/heap/cbuf/timer/VFS/SFC/deep-sleep runtime |
| `src/data/` | `rodata_tables.c`, `emb_tables.c`, `data_init.c`, `data_code_footer.c`, `bss_layout.c` | Ordered C11 `.rodata`, `.data`, `.bss1`/`.bss2`, and `D2AC` footer |
| `include/` | `ac632n/{mmio,rom_api,types}.h`, `tk5/*.h` | Shared typed headers used by both `q32s` firmware and host ASan/UBSan tests |
| `config/` | `cfw_profiles.json` | Declarative feature-flag build profiles (`cfw-midsleep`, `stock-1.20`) |

---

## 6. Adding a New CFW Feature

1. Declare a feature macro default (`0`) in [`include/tk5/config.h`](../include/tk5/config.h).
2. Add or update a profile in [`config/cfw_profiles.json`](../config/cfw_profiles.json) enabling your macro.
3. Implement your feature in the appropriate `src/` module (guarding device-only MMIO with `#if !defined(TK5_HOST_TEST)` so pure logic stays testable on the host).
4. Add unit/simulation coverage under `tests/c/` and `tests/`.
5. Build and verify with `pytest` + `tools/build_app_elf.py --profile <name>` + `tools/pack_ufw.py`.
