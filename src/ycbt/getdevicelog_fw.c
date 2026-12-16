/* NON_MATCHING — readable map of GetDeviceLog 0x0208.
 * MATCHING: asm/FUN_01e113f0.s (thunk) + asm/FUN_01e102f4.s (body).
 * Source: q32s-out/wave40-force.txt + wave41-force.txt.
 * Cite-only deepening (2026-12-14): 0x0208 is USERLOG-only (FatFS reader of
 * 64 B journal records), NOT an ADV stop and NOT soft-poweroff — ADV ownership
 * is JL stack + CUS_ADVT/ADVT timers (getdevicelog_fw.h Cite-only;
 * power_events_fw.h: soft-poweroff = POWER_LOW-only halt). No flash/OTA/AE00.
 * shortcut: this does not reimplement FatFS/ROM memset; host tests stay in
 *           parity/ycbt_userlog.c. Upgrade when linking a real app.bin.
 */
#include "getdevicelog_fw.h"

/* Documented phases only — not a stock-byte substitute. */
enum {
    TK5_GDL_FIRST = 0, /* open journal, send {2,8} + status */
    TK5_GDL_MID = 1,   /* stream formatted chunks */
    TK5_GDL_LAST = 2,  /* 0xFF tail + clear uRam00004378/7a/76 */
};

int tk5_getdevicelog_phase(unsigned chunk_idx, unsigned total_chunks)
{
    if (chunk_idx == 0 && total_chunks == 0)
        return TK5_GDL_FIRST;
    if (total_chunks != 0 && (int)chunk_idx < (int)(total_chunks - 1))
        return TK5_GDL_MID;
    return TK5_GDL_LAST;
}
