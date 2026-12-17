/* YCBT 0x0200 deviceInfo — exact stock .L_01e10cea reply builder & magic check.
 *
 * Verified against asm/reloc/10_text1_tu00.S (.L_01e10cea, sp+204..sp+227):
 *   Request payload: must start with "GC" (0x47, 0x43); else status 0xFE.
 *   24-byte reply layout (relative to out[0] == sp+204):
 *     [0]      = 0xA3 (device ID low)
 *     [1]      = 0x00 (device ID high)
 *     [2]      = CONFIG_TK5_FW_MINOR (stock: 20 = 0x14)
 *     [3]      = CONFIG_TK5_FW_MAJOR (stock: 1  = 0x01)
 *     [4]      = batt_state (0=normal, 1=low<=9%, 2=charging)
 *     [5]      = battery_pct (0..100)
 *     [6]      = 0x00
 *     [7]      = flag_xor1 ^ 1 (stock: b[r4+272] ^ 1 -> b[sp+211])
 *     [8]      = 0x00          (stock: b[sp+212] = 0)
 *     [9]      = 0x03          (stock: b[sp+213] = 3)
 *     [10..13] = 0x00
 *     [14..15] = 0x0001 LE     (stock: h[sp+218] = 1)
 *     [16..17] = 0x00
 *     [18]     = 0x01          (stock: b[sp+222] = 1)
 *     [19..23] = 0x00
 */
#include "tk5/ycbt.h"

int tk5_deviceinfo_magic_ok(const uint8_t *payload, size_t len)
{
    if (payload == NULL || len < 2u) {
        return 0;
    }
    return (payload[0] == TK5_DEVICEINFO_MAGIC_0 &&
            payload[1] == TK5_DEVICEINFO_MAGIC_1)
               ? 1
               : 0;
}

uint8_t tk5_deviceinfo_batt_state(uint8_t battery_pct, uint8_t is_charging)
{
    if (is_charging != 0u) {
        return TK5_DEVICEINFO_BATT_CHARGING;
    }
    if (battery_pct <= TK5_DEVICEINFO_LOW_BATT_PCT) {
        return TK5_DEVICEINFO_BATT_LOW;
    }
    return TK5_DEVICEINFO_BATT_NORMAL;
}

int tk5_deviceinfo_build_reply(uint8_t out[TK5_DEVICEINFO_REPLY_LEN],
                               uint8_t battery_pct,
                               uint8_t batt_state,
                               uint8_t flag_xor1)
{
    size_t i;

    if (out == NULL) {
        return -1;
    }
    for (i = 0u; i < TK5_DEVICEINFO_REPLY_LEN; ++i) {
        out[i] = 0u;
    }

    out[0]  = (uint8_t)TK5_DEVICEINFO_DEV_ID_LO;
    out[1]  = (uint8_t)TK5_DEVICEINFO_DEV_ID_HI;
    out[2]  = (uint8_t)(CONFIG_TK5_FW_MINOR & 0xFFu);
    out[3]  = (uint8_t)(CONFIG_TK5_FW_MAJOR & 0xFFu);
    out[4]  = batt_state;
    out[5]  = battery_pct;
    out[7]  = (uint8_t)(flag_xor1 ^ 1u);
    out[8]  = 0u;
    out[9]  = 3u;
    out[14] = 1u;
    out[15] = 0u;
    out[18] = 1u;

    return (int)TK5_DEVICEINFO_REPLY_LEN;
}

int tk5_deviceinfo_parse_reply(const uint8_t in[TK5_DEVICEINFO_REPLY_LEN],
                               tk5_deviceinfo_t *out)
{
    if (in == NULL || out == NULL) {
        return -1;
    }
    out->device_id   = (uint16_t)((uint16_t)in[0] | ((uint16_t)in[1] << 8));
    out->fw_minor    = in[2];
    out->fw_major    = in[3];
    out->batt_state  = in[4];
    out->battery_pct = in[5];
    out->flag_xor1   = (uint8_t)(in[7] ^ 1u);
    return 0;
}

#if !defined(TK5_HOST_TEST)
#include "tk5/power.h"

/* Stock .L_01e10cea carved as REPLACE leaf: magic GC, pack 24B, TX or NACK 0xFE. */
void fn_01e10cea(uint8_t *frame, uint8_t *ram4240, uint8_t *ram0b10)
{
    uint8_t type2[2];
    uint8_t reply[TK5_DEVICEINFO_REPLY_LEN];
    uint8_t nack;
    uint8_t pct;
    uint8_t state;

    (void)ram0b10;
    type2[0] = (uint8_t)(frame[0] & 0x7fu);
    type2[1] = frame[1];

    if (tk5_deviceinfo_magic_ok(frame + 4, 2u) == 0) {
        nack = 254u;
        fn_01e0f07c(type2, &nack, 1u);
        return;
    }

    pct = fn_01e075ea();
    state = tk5_deviceinfo_batt_state(
        pct, (uint8_t)(fn_01e09590() != 0));
    (void)tk5_deviceinfo_build_reply(reply, pct, state, ram4240[272]);
    fn_01e0f07c(type2, reply, (uint32_t)TK5_DEVICEINFO_REPLY_LEN);
}
#endif /* !TK5_HOST_TEST */
