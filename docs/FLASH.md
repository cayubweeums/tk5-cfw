# TK5 flash preflight (any MAC)

Dual-pass JieLi RCSP OTA over BLE characteristic `AE00`. Brick / soft-brick risk is real — use a spare when possible.

## Requirements

| Item | Rule |
| --- | --- |
| Image | CDN-shaped `.ufw` only (~535 KiB). Do **not** flash fat ~1.2 MiB wrappers. |
| Auth | `libjl_ota_auth.so` (x86_64) from the SmartHealth APK — place under `local-auth/`. **Not redistributed.** |
| Confirm | Exact **MAC** + exact **UFW path** before `--i-confirm-flash`. |
| Battery | ≥ `min_battery_pct` from `firmware.json` (default 30%). Prefer case-seat near the flash radio. |
| Link | Live ADV with RSSI ≥ ~−75 dBm on the adapter running the client. |
| Deps | Python 3.11+, `bleak` |

## Procedure

1. **Scan before connect** — never connect on a stale/empty address. Wait/rescan ≥30–60s after any prior GATT session.
2. **Auth smoke (optional)** — `python3 local-auth/ae00_auth_smoke.py --address <MAC>` must reach mutual auth (`02‖pass`). Stop there for smoke; no OTA opcodes.
3. **Preflight** — `ae00_ota_client.py preflight --address <MAC> --ufw <path>` (auth + target info + inquire; **no** EnterUpdateMode).
4. **Upgrade** — same args + `--i-confirm-flash`.
   - **Pass 1** ends with status **128** → ring reboots into loader on **MAC+1**. Fresh scan for name `TK5` / AE00.
   - **Pass 2** streams the rest until E6 status 0.
5. **Progress** — client logs `sent/total (pct%)` via `progress_cb`. Surface those; do not invent a second channel.

## Status codes

| Code | Meaning | Action |
| --- | --- | --- |
| **128** | Real E8 staging → loader | Hunt **MAC+1** after fresh ADV scan |
| **9** | Short-stage / same-identity abort | Soft reconnect **same** app MAC — do **not** hunt MAC+1 |
| E6 **0** | Verified | Wait for app-MAC ADV (quiet minutes are normal) |

## Post-flash

- Version proof = live YCBT `0x0200` only (HA `sw_version` can lag).
- Charge after dual-pass; battery often drops hard.
- App-mode marker = Heart Rate + `fee7` / YCBT `be940` on the **app** MAC.

## Transport invariants (must ship together)

1. Native RCSP auth oracle (`function_E1test` via vendor `.so` + libc shim).
2. Exact device-requested **E5** lengths (do not clamp to `mtu-3-10`); ATT-chunk inside the write path.
3. Write-with-response + **one** GATT write lock (concurrent writes stall ~1.2% of large pass 2).
4. Scan-before-connect for every connect, including post-128 loader.

## Safety

- Do not redistribute CDN stock blobs or the vendor `.so`.
- Do not reflash after a verified dual-pass while ADV is merely quiet.
- Intentional CFW (e.g. 1.22 mid-sleep) is optional — stock CDN remains the default HA path.

## Phase 6 First-Flash Verification & Rollback Runbook (Spare Ring First)

Never run `--i-confirm-flash` without explicit **exact MAC + exact UFW path** confirmation. Always verify on a **spare TK5 ring** before touching a daily driver.

1. **Build & verify UFW locally**
   ```bash
   python3 scripts/ci_build_release_ufw.py --version 1.24 --out dist/tk5-cfw-1.24.ufw --require-tip-match
   pytest tests/test_phase6_abi_safety.py tests/test_firmware_json.py -v
   ```
2. **Pre-flash baseline & preflight (read-only, no OTA write)**
   ```bash
   python3 tools/hw_smoke_suite.py --mac <SPARE_MAC>
   python3 local-auth/ae00_ota_client.py preflight --address <SPARE_MAC> --ufw dist/tk5-cfw-1.24.ufw
   ```
   Confirm battery ≥ 30%, RSSI ≥ −75 dBm, and live `0x0200` `deviceInfo` succeeds.
3. **Dual-pass flash (explicit opt-in only)**
   ```bash
   python3 local-auth/ae00_ota_client.py upgrade --address <SPARE_MAC> --ufw dist/tk5-cfw-1.24.ufw --i-confirm-flash
   ```
   Expect Pass 1 status **128** → fresh scan on **MAC+1** → Pass 2 E6 status **0**. Wait ≥ 30–60s for app-MAC ADV.
4. **Post-flash parity smoke suite**
   ```bash
   python3 tools/hw_smoke_suite.py --mac <SPARE_MAC> --expect-fw 1.24
   ```
   Verify:
   - `0x0200` `deviceInfo` reports `1.24` (proves `--version` propagation & clean boot).
   - `0x0100` `setTime` + `0x0208` `GetDeviceLog` (`USERLOG` intact, no crash).
   - Read-only history sync (`0x0502/04/06/08/09/33`) and worn live PPG (`0x032F` HR/BP/SpO2).
   - Overnight wear test: sleep-form records persist with `0x55AA1234` magic and mid-sleep `S:2..S:6` `USERLOG` entries appear cleanly.
5. **Rollback path**
   - Because `uboot` and `ota.bin` are untouched and `_ota_reboot_trampoline` (`reti = 0x106060`) is verified by `tests/test_phase6_abi_safety.py`, flash back to the known-good stock 1.20 or `v1.22.1` `.ufw` using the exact same `ae00_ota_client.py upgrade --address <SPARE_MAC> --ufw <KNOWN_GOOD_UFW> --i-confirm-flash` flow (with explicit confirmation).
