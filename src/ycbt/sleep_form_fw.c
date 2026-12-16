/* NON_MATCHING — form tag → live stage. Gate B: parity/ycbt_sleep_form.c
 *
 * Cite-only deepening (2026-12-14):
 * - Form F1–F4; Nap wire 0xF5 ≠ form tag (sleep_form_fw.h); poison FSM ban.
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "sleep_form_fw.h"

uint8_t tk5_form_tag_to_stage(uint8_t tag)
{
    switch (tag) {
    case TK5_FORM_TAG_LIGHT:
        return TK5_STAGE_LIGHT;
    case TK5_FORM_TAG_DEEP:
        return TK5_STAGE_DEEP;
    case TK5_FORM_TAG_REM:
        return TK5_STAGE_REM;
    case TK5_FORM_TAG_AWAKE:
        return TK5_STAGE_WAKE;
    default:
        return 0;
    }
}
