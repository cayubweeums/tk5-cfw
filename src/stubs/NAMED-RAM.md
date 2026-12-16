# Named RAM / ROM callbacks (stock 1.20)

Cite-only deepening (2026-12-14):
- Slot macros live in `rom_sdk.h` (`local-romsdk-cite-deepen-20261214.md`); this file is the role catalog.
- `0x4504` dual-use CLOSED (LED desc copy = measure `+0x104` word, stock NULL) — LED ≠ LIVE TX `e5ee`.
- OTA TX arena `0x3ed8/3edc/3ede` ↔ `FUN_01e01056` / btctrler op 0xb; day steps `0x2764` Orbit max-bucket.
- `rom_weak.c` smoke fakes ≠ flash (`local-romweak-cite-deepen-20261214.txt`); flash vehicle = packer-valid CDN UFW.
- Soft census: Soft residual declare-only ROM Cite **CLOSED** (`frame-wave79-residual-absorb-20261214.md`); optional WAVE* Cite backlog **CLOSED** (`WAVE1` absorbed; WAVE2/WAVE4 Frame-cited; WAVE55–50 MISSING; ROM `@0x4af8`/`@0x4b4c`/`@0x4b50` still declare-only).

Declare-only catalog for `rom_sdk.h`. Bodies live in ROM/uboot — do not invent.

## App-installed / product RAM slots

| Abs (low) | Macro / name | Role |
| --- | --- | --- |
| `0x4af8` | `TK5_RAM_LED_PWM_CB` | LED terminal `FUN_01e02e62` → `(*cb)(opcode)` |
| `0x4400` | measure obj base | lit `@0x1e08964`; HR `@0x4518` (=+0x118) |
| `0x4504` | LED PWM desc copy **and** measure-obj `+0x104` | Dual-use abs: `FUN_01e057ee` copies 0x10 LED desc here; measure ntf hook (`TK5_MEAS_OBJ_NTF_CB`) is the **same** word — stock **NULL** (CLOSED; never reopen as installer). LED path ≠ measure LIVE TX (soft-timer `e5ee`) |
| `0x4508`/`0x450a` | measure/LED flags/active | `FUN_01e057ee` / WAVE66; HR handler reads `+0x108` |
| `0x454f` | LED ready | `FUN_01e05d82` |
| `0x4570`/`0x4574` | PWM state / prior-stop cb | stop sets state=6 |
| `0x4b44` | `TK5_RAM_SLEEP_WEAR_CB` | sleep_wear_state → `(*cb)(1, status!=4)` |
| `0x4b4c` / `0x4b50` | charge-query ROM cbs | `FUN_01e03e6c` |
| `0x4240` | `TK5_RAM_ADVT_FLAG` | ADVT soft-timer flag |
| `0x4290` | `TK5_RAM_ADVT_TIMER` | ADVT ~60s restart |
| `0x398c` | `TK5_RAM_CUS_ADVT_TMR` | CUS_ADVT soft timer |
| `0xa78` | `TK5_RAM_SOFT_TMR_HD` | soft-timer list head |
| `0x3cb0` | bphr cb slot | `FUN_01e0deba` install |
| `0x4a70` | algo/TBH cluster base | memcpy 0x100; `4a7c/4aa4/4acc=FUN_01e08934` |
| `0x4b74` | FatFS geometry size | wave82 — **not** measure `+0x104` |
| `0xb11` | fuel % | `bRam00000b11` ← `FUN_01e075ea` |
| `0x2764` | day steps (`STEPS_DAY_TOTAL`) | Orbit max(SPORT sum, ALL STEPS@4); SPORT rec STEPS u16@8 |
| `0x3b04`/`0x3b08`/`0x3b0c`/`0x3b14` | OTA arena | `FUN_01e00f0c` / RX `FUN_01e01756` |
| `0x3ed8`/`0x3edc`/`0x3ede` | OTA TX | base / nibble / active — `FUN_01e01056` |
| `0x403c`/`0x4040` | OTA status | `FUN_01e01802` state + cb |
| `0x3938` | OTA flag | gates status-2 path |

## Sleep object (via `*(0x3ab0+0xec)`)

| Rel | Name | Role |
| --- | --- | --- |
| `+0xeb` | stage | 2 LIGHT / 3 DEEP / 4 REM / 5 WAKE |
| `+0xed` | wear_abandon | `1` = not-asleep / wear-off |
| `+0xea` | companion | set `2` on wear-on; cleared on abandon |
| `+0x100` | session | cleared on `exit on wear off` |

## IMU wear obj (FUN_01e09fb2)

| Rel | Role |
| --- | --- |
| `+0x441` | axes in band (5..0x50) |
| `+0x442` | sticky out-of-band |
| `+0x443` | quality boolean |
| `+0x444` | counter (<3) |

Evidence: `LED-FINDINGS.md`, `SLEEP-WEAR-GATE.md`, `CUS-ADVT-FINDINGS.md`, maps in `tk5-app-bin-maps.md`.
