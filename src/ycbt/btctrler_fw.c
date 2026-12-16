/* BT controller — soft NON_MATCHING drafts (INCLUDE_ASM keep). */
#include "btctrler_fw.h"

/* Device-side NON_MATCHING draft of FUN_01e2c2ec (Gate A stock_size=18 @ 0x1E2C2EC
 * AUTHORITATIVE; report identical 18/18). Zero-call fully-inline; bare rts @+0x10.
 * Singly-linked list unlink: r0=start node, r1=needle; walk [cur] until ==needle,
 * then [cur]=[needle]. Arity void(void *start, void *node) from .lst live-in r0/r1.
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_bt_list_unlink_c2ec(void *start, void *node)
{
    void *cur;
    void *nxt;

    if (node == (void *)0)                      /* .lst +0x0: if (r1 == 0) goto +0x10 */
        return;

    for (cur = start; ; cur = nxt) {            /* .lst +0x2: r2 = r0 (loop re-entry) */
        if (cur == (void *)0)                   /* .lst +0x4: if (r2 == 0) goto +0x10 */
            return;
        nxt = *(void **)cur;                    /* .lst +0x6: r0 = [r2+0] */
        if (nxt == node) {                      /* .lst +0x8: if (r0 != r1) goto +0x2 */
            *(void **)cur = *(void **)node;     /* .lst +0xc/+0xe: r0=[r1+0]; [r2+0]=r0 */
            return;                             /* .lst +0x10: rts */
        }
    }
}
