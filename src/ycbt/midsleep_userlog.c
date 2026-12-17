/* Mid-sleep USERLOG mirror — C replacement for tools/patch_intent_midsleep.py cave wrap.
 *
 * When linked with -DCONFIG_TK5_MIDSLEEP_USERLOG=1 and the asm call site at
 * .L_01e1179c retargeted to tk5_midsleep_userlog_wrap, every 0x0504 SLEEP query
 * path that previously called fn_01e041a0 first peeks the live sleep-stage byte
 * at *( *(uint32_t *)0x3B9C + 0xEB ). Stages 2..6 emit "S:%u" into USERLOG, then
 * the original format/args are forwarded. Zero RAM writes beyond USERLOG itself.
 */
#include "tk5/config.h"

#include <stdint.h>

#if defined(CONFIG_TK5_MIDSLEEP_USERLOG) && CONFIG_TK5_MIDSLEEP_USERLOG

/* Stock USERLOG printf-style append (kept as asm unless separately REPLACE'd). */
void fn_01e041a0(const char *fmt, ...);

#define TK5_MIDSLEEP_STAGE_PTR_SLOT 0x3B9Cu
#define TK5_MIDSLEEP_STAGE_OFF      0xEBu
#define TK5_MIDSLEEP_STAGE_MIN      2u
#define TK5_MIDSLEEP_STAGE_MAX      6u

/* 8-byte aligned literal so .rodata growth stays 4-byte clean for .text2. */
static const char tk5_midsleep_stage_fmt[8] = "S:%u";

static uint8_t tk5_midsleep_peek_stage(void)
{
    uint32_t ctx = *(volatile uint32_t *)(uintptr_t)TK5_MIDSLEEP_STAGE_PTR_SLOT;

    if (ctx == 0u) {
        return 0u;
    }
    return *(volatile uint8_t *)(uintptr_t)(ctx + TK5_MIDSLEEP_STAGE_OFF);
}

/* Call-site ABI matches stock: r0=fmt, r1=a, r2=b (three fixed args at .L_01e1179c). */
void tk5_midsleep_userlog_wrap(const char *fmt, uint32_t a, uint32_t b)
{
    uint8_t stage = tk5_midsleep_peek_stage();

    if (stage >= TK5_MIDSLEEP_STAGE_MIN && stage <= TK5_MIDSLEEP_STAGE_MAX) {
        fn_01e041a0(tk5_midsleep_stage_fmt, (uint32_t)stage);
    }
    fn_01e041a0(fmt, a, b);
}

#else /* !CONFIG_TK5_MIDSLEEP_USERLOG */

/* Keep the TU non-empty / -Werror-clean for default --with-c-tree builds. */
int tk5_midsleep_userlog_disabled(void)
{
    return 0;
}

#endif /* CONFIG_TK5_MIDSLEEP_USERLOG */
