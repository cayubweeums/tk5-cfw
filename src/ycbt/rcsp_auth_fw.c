/* NON_MATCHING — AUTH_OK host reply + device-side FUN_01e01606 draft.
 *
 * Gate B: documentation-grade for device path. Stock owner remains
 * asm/FUN_01e01606.s (kind=asm, INCLUDE_ASM, stock_size=250).
 * Do NOT flip units.json. AUTH ≠ OTA — never stream UFW here.
 *
 * Device ABI (.lst): r0=pkt; first byte = type.
 *   0 → challenge/init (memcpy 16 + TX 17)
 *   1 → host challenge verify → reply 02||"pass" (5B)
 *   2 → host AUTH_OK "pass" LE check → set flag @r5+36 |=1
 */
#include "rcsp_auth_fw.h"

extern void     tk5_rcsp_memcpy(void *dst, const void *src, uint32_t n);
extern void     tk5_rcsp_tx(uint32_t ch, uint8_t *buf, uint32_t len); /* .lst TX helper */
extern uint32_t tk5_rcsp_auth_verify(const uint8_t *chal, uint8_t *out16);

/* Cite-only RCSP auth state; not invented installers. */
extern volatile uint8_t  tk5_rcsp_auth_flags; /* b[0x38B0+36] */
extern volatile uint32_t tk5_rcsp_tx_ready;   /* [0x3AB0+76] */
extern volatile uint8_t  tk5_rcsp_auth_ok;    /* b[0x3AB0+80] */

int tk5_rcsp_auth_ok_reply(uint8_t *out, size_t n)
{
    if (!out || n < 5)
        return -1;
    out[0] = (uint8_t)TK5_RCSP_AUTH_OK_TYPE;
    out[1] = 'p';
    out[2] = 'a';
    out[3] = 's';
    out[4] = 's';
    return 5;
}

/* Device-side draft of FUN_01e01606 — NON_MATCHING; INCLUDE_ASM owns flash. */
uint32_t tk5_rcsp_auth_device(const uint8_t *pkt)
{
    uint8_t type;
    uint8_t buf[56];
    uint32_t pass_le;

    if (!pkt)
        return 0;
    type = pkt[0];

    if (type == 2u) {                   /* .lst 0x1c: AUTH_OK from peer */
        pass_le = (uint32_t)pkt[1]
                | ((uint32_t)pkt[2] << 8)
                | ((uint32_t)pkt[3] << 16)
                | ((uint32_t)pkt[4] << 24);
        if (pass_le != TK5_RCSP_PASS_U32) /* .lst 0x6c: "pass" LE */
            return 0;
        tk5_rcsp_auth_flags |= 1u;      /* .lst 0x7a */
        /* TX / mirror path abbreviated — INCLUDE_ASM owns call graph */
        return 0;
    }

    if (type == 1u) {                   /* .lst 0x20: verify → reply pass */
        if (tk5_rcsp_auth_verify(pkt + 1, buf) != 0)
            return 0;
        tk5_rcsp_auth_flags |= 2u;      /* .lst 0xc2 */
        buf[0] = (uint8_t)TK5_RCSP_AUTH_OK_TYPE;
        buf[1] = 'p';
        buf[2] = 'a';
        buf[3] = 's';
        buf[4] = 's';
        if (tk5_rcsp_tx_ready)
            tk5_rcsp_tx(0, buf, 5);
        tk5_rcsp_auth_ok = 1u;          /* .lst 0xf2 */
        return 1;
    }

    if (type == 0u) {                   /* .lst 0x24: init / random */
        /* memset+cipher+TX 17 — INCLUDE_ASM owns ROM helpers */
        (void)buf;
        return 0;
    }

    return 0;
}
