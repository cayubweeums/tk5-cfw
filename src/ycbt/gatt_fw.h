/* BLE GATT UUID / ATT handles from app.bin @ ~0x1e38280 (NON_MATCHING).
 * Gate B: parity/ycbt_gatt_uuids.*
 *
 * Cite-only deepening (2026-12-14 Gate C LIVE):
 * - ADV UUIDs can lie vs GATT — trust GATT: AE00-only = loader mode;
 *   YCBT BE94 present = app mode. Observed upgrade19–30 recover path.
 * - RCSP OTA plane is AE00/AE01/AE02 (outside YCBT ATT cluster); AUTH_OK
 *   then data plane in rcsp_auth_fw / rcsp_ota_fw — never stream UFW unless
 *   exact MAC+file. YCBT health/history stays BE94 ATT handles below.
 */
#ifndef TK5_YCBT_GATT_FW_H
#define TK5_YCBT_GATT_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_UUID16_YCBT 0xBE94u
#define TK5_UUID16_FEE7 0xFEE7u
#define TK5_UUID16_NUS  0x6E40u
#define TK5_UUID16_AE00 0xAE00u /* RCSP OTA — outside YCBT ATT cluster @0x1e38280 */
#define TK5_UUID16_AE01 0xAE01u /* RCSP write */
#define TK5_UUID16_AE02 0xAE02u /* RCSP notify */

#define TK5_ATT_HDL_YCBT_SVC      0x000au
#define TK5_ATT_HDL_YCBT_CHAR_CMD 0x000bu
#define TK5_ATT_HDL_YCBT_CHAR_NTF 0x0010u
#define TK5_ATT_HDL_FEE7_SVC      0x0019u
#define TK5_ATT_HDL_HR_SVC        0x006cu

extern const uint8_t TK5_UUID128_YCBT_BASE[16];
extern const uint8_t TK5_UUID128_NUS_SERVICE[16];

int tk5_uuid16_is_ycbt(uint16_t u);
int tk5_uuid16_is_nus_family(uint16_t u);

#ifdef __cplusplus
}
#endif

#endif
