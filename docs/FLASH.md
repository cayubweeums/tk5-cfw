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
