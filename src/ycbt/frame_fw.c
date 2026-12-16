/* NON_MATCHING — frame geometry + delete refuse. Gate B: parity/ycbt_frame.c
 *
 * Cite-only deepening (2026-12-14):
 * - frame_fw.h Cite-only; HDR+CRC = payload+6; never send history-delete unless asked.
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "frame_fw.h"

uint16_t tk5_frame_total_from_payload(uint16_t payload_len)
{
    return (uint16_t)(payload_len + TK5_FRAME_HDR_CRC);
}

int tk5_frame_is_history_delete(uint16_t ftype)
{
    uint8_t lo = (uint8_t)(ftype & 0xFFu);

    return ((ftype >> 8) == 0x05u) && (lo >= 0x40u) && (lo <= 0x4Fu);
}

/* Device-side draft of FUN_01e0f07c (86B) — alloc+fill TX buf then dual notify.
 * .lst: if !len||!src return; alloc(len+6); copy type bytes; len BE @+2/+3;
 * memcpy payload; two post helpers. ROM alloc/post declare-only. INCLUDE_ASM. */
extern uint8_t *tk5_frame_alloc(uint32_t nbytes); /* .lst call @+0x10 */
extern void     tk5_frame_alloc_fail(void);       /* .lst @+0x18 if null */
extern void     tk5_frame_memcpy(uint8_t *dst, const uint8_t *src, uint32_t n); /* @+0x34 */
extern void     tk5_frame_post_a(uint8_t *buf, uint32_t len16); /* .lst @+0x42 */
extern void     tk5_frame_post_b(uint8_t *buf, uint32_t len16); /* .lst @+0x50 */

void tk5_frame_tx_pack(const uint8_t hdr[2], const uint8_t *payload, uint32_t plen)
{
    uint8_t *buf;
    uint32_t total;
    uint32_t len16;

    if (payload == 0 || plen == 0)            /* .lst 0x8–0xa */
        return;
    total = plen + 6u;                       /* .lst 0xc r8 = r5+6 */
    buf = tk5_frame_alloc(total);
    if (buf == 0) {
        tk5_frame_alloc_fail();
        return;
    }
    buf[0] = hdr[0];                         /* .lst 0x1c–0x22 */
    buf[1] = hdr[1];
    buf[2] = (uint8_t)(total & 0xffu);       /* .lst 0x2a LE low */
    buf[3] = (uint8_t)((total >> 8) & 0xffu); /* .lst 0x24–0x28 */
    tk5_frame_memcpy(buf + 4, payload, plen); /* .lst 0x2e–0x34 */
    len16 = ((uint32_t)buf[3] << 8) | buf[2]; /* .lst 0x38–0x3c */
    tk5_frame_post_a(buf, len16);
    len16 = ((uint32_t)buf[3] << 8) | buf[2];
    tk5_frame_post_b(buf, len16);            /* .lst 0x46–0x50 */
}
