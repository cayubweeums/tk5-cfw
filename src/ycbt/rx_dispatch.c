/* NON_MATCHING — YCBT RX demux documentation companion to rx_dispatch.h.
 * MATCHING entry: asm/FUN_01e10ab8.s (192 B) — prologue through type_hi TBH.
 * Source: tk5-app-bin-maps + insn-rx-switch. ForceDecomp of oversized window fails.
 *
 * Cite-only deepening (2026-12-14):
 * - rx_dispatch.h Cite-only; TBH type_hi demux; never ForceDecomp poison sleep-FSM range.
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "rx_dispatch.h"

#include <stddef.h>

typedef struct {
    uint16_t ftype;
    const char *role;
} tk5_ftype_row_t;

static const tk5_ftype_row_t k_ftypes[] = {
    {0x0100u, "setTime"},
    {0x0200u, "deviceInfo"},
    {0x0208u, "GetDeviceLog"},
    {0x020Du, "GetHistoryOutline_FC"},
    {0x0226u, "GetSleepStatus_FC"},
    {0x032Fu, "StartStopMeasure"},
    {0x0502u, "SPORT_history"},
    {0x0504u, "SLEEP_history"},
    {0x0506u, "HEART_history"},
    {0x0508u, "BLOOD_history"},
    {0x0509u, "ALL_history"},
    {0x0533u, "BODY_history"},
};

const char *tk5_ycbt_type_hi_role(unsigned hi)
{
    switch (hi & 0xffu) {
    case 0:
    case 1:
    case 4:
        return "control_or_setTime";
    case 2:
        return "deviceInfo_family";
    case 3:
        return "measure";
    case 5:
        return "history";
    default:
        return "unsupported_or_FC";
    }
}

const char *tk5_ycbt_ftype_role(uint16_t ftype)
{
    size_t i;
    for (i = 0; i < sizeof(k_ftypes) / sizeof(k_ftypes[0]); i++) {
        if (k_ftypes[i].ftype == ftype)
            return k_ftypes[i].role;
    }
    return NULL;
}
