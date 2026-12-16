/* NON_MATCHING — USERLOG geometry helpers.
 * Cite-only deepening (2026-12-14): journal geometry cites userlog_fw.h and
 * parity/ycbt_userlog.* (seek off = index << 6; TK5_USERLOG_RECORD_BYTES).
 * 0x0208 is USERLOG-only, NOT an ADV go-dark opcode — ADV quiet after a heavy
 * dump is owned by JL stack + CUS_ADVT/ADVT timers (q32s-out/ADV-DARK-FINDINGS.md;
 * getdevicelog_fw.h / advt_fw.h Cite-only). Soft-poweroff ≠ ADV: that halt is
 * POWER_LOW-only (power_events_fw.h). No flash/OTA/AE00 implied here.
 */
#include "userlog_fw.h"

uint32_t tk5_userlog_seek_off(uint32_t index)
{
    return index << 6;
}

int tk5_userlog_needs_rotate(uint32_t count)
{
    return count >= TK5_USERLOG_ROTATE_AT;
}

uint32_t tk5_userlog_after_rotate(void)
{
    return TK5_USERLOG_ROTATE_TO;
}

int tk5_userlog_payload_ok(uint32_t formatted_len)
{
    return formatted_len <= TK5_USERLOG_PAYLOAD_MAX;
}

int tk5_userlog_magic_ok(uint32_t magic)
{
    return magic == TK5_USERLOG_MAGIC;
}

/* Device-side NON_MATCHING draft of FUN_01e040ae (Gate A stock_size=12 @ 0x1E040AE AUTHORITATIVE) —
 * USERLOG magic gate: return b[0x3CB0+144] (=0x3D40). Fully inline; closed rts. INCLUDE_ASM keep. */
int tk5_userlog_magic_gate(void)
{
    return (int)*(volatile uint8_t *)(uintptr_t)(0x3CB0u + 144u); /* .lst +0x0/+0x6: r0=0x3CB0; b[r0+144]; +0xa rts */
}

uint32_t tk5_fatfs_locked_xfer(uint32_t a0, uint32_t a1, uint32_t a2); /* call2 @+14 → VA 0x1E04446 = absorbed tk5_fatfs_locked_xfer (FUN_01e04446); extern dup of fatfs_fw.h decl, no include cycle */
int tk5_userlog_recovery_probe(void);
void tk5_userlog_recovery_use_handle(uint32_t handle);
void tk5_userlog_recovery_commit(void);

/* Device-side draft of FUN_01e046ca (Gate A 44) — USERLOG recovery wipe.
 * WAVE62: probe; handle @[0x38B0+328]; magic 0x12345678 @0x2b24; count @0x2b28=0.
 * INCLUDE_ASM keep. */
void tk5_userlog_recovery(void)
{
    volatile uint32_t *st = (volatile uint32_t *)(uintptr_t)0x38B0u;
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x29D8u;

    if (tk5_userlog_recovery_probe() == 0)               /* .lst call; if r0==0 */
        return;
    tk5_userlog_recovery_use_handle(*(volatile uint32_t *)(uintptr_t)((uintptr_t)st + 328u));
    *(volatile uint32_t *)(uintptr_t)((uintptr_t)base + 332u) = TK5_USERLOG_MAGIC; /* 0x2b24 */
    *(volatile uint32_t *)(uintptr_t)((uintptr_t)base + 336u) = 0u;                 /* 0x2b28 */
    tk5_userlog_recovery_commit();
}

/* Device-side draft of FUN_01e0a3a6 (Gate A stock_size=48 AUTHORITATIVE @0x1E0A3A6).
 * Magic/count probe leaf: gate check; if gated off, return. Locked xfer over handle
 * slot 0x2B24 (WAVE62 cite); magic mismatch OR count >= 129 -> sibling recovery.
 * call1 = deepened tk5_userlog_magic_gate @ VA 0x1E040AE; call2 = absorbed tk5_fatfs_locked_xfer @0x1E04446;
 * call3 = absorbed tk5_userlog_recovery @0x1E046CA. INCLUDE_ASM keep; kind not flipped. */
void tk5_userlog_magic_probe(void)
{
    volatile uint32_t *hdr = (volatile uint32_t *)(uintptr_t)0x2B24u; /* handle slot, WAVE62 */

    if (tk5_userlog_magic_gate() == 0)      /* .lst @+2: call helper_a; if r0==0 goto epilogue */
        return;
    tk5_fatfs_locked_xfer((uint32_t)(uintptr_t)hdr, 34u, 8u); /* .lst @+14: r0=r4(0x2B24), r1=34, r2=8 */
    if (*hdr != TK5_USERLOG_MAGIC || hdr[1] >= 129u)
        tk5_userlog_recovery();             /* .lst @+2a: call helper_c (magic!=0x12345678 or count>=129) */
}

/* Device-side NON_MATCHING draft of FUN_01e041a0 (Gate A stock_size=282 AUTHORITATIVE @0x1E041A0).
 * USERLOG journal append (WAVE58): handle @[0x38B0+328]; magic gate REUSE; FatFS rotate/seek/write.
 * Helpers outside Gate A = declare-only (local aliases; no #include settime/sleep/fatfs/power_events).
 * INCLUDE_ASM keep; units.json kind not flipped. */
void     tk5_userlog_call_0408e(void); /* .lst +0x14 bare → VA 0x1E0408E size=18 */
uint32_t tk5_userlog_call_04076(void); /* .lst +0x16 bare → VA 0x1E04076 size=24; settime owns tk5_settime_prior */
void     tk5_userlog_call_03d44(void *out, uint32_t ts); /* .lst +0x1e bare → VA 0x1E03D44 size=272; sleep owns unpack */
/* Helper FUN_01e35084 stock_size=518 @0x1E35084 — tbb mid-window; declare-only. */
int      tk5_userlog_call_35084(char **dst_slot, char *end_or_z, const char *msg_or_fmt); /* .lst → VA 0x1E35084 */
/* Device-side NON_MATCHING draft of FUN_01e352c6 (Gate A 30 @0x1E352C6 AUTHORITATIVE) —
 * save r2/r3; local dst; r1=0; r2=fmt; call helper @0x1E35084. a/b/c live via stacked frame
 * (Gate A [sp]=sp+16 → saved r2); vararg walk unmodeled. INCLUDE_ASM keep. */
int tk5_userlog_fmt_352c6(char *dst, const char *fmt, uint32_t a, uint32_t b, uint32_t c)
{
    char *local = dst; /* .lst +0x8: [sp+4]=r0 */

    (void)a;
    (void)b;
    (void)c; /* .lst +0x0 save {r3,r2}; +0xa r3=sp+16 → stacked a/b; 5th c above — helper reads */
    return tk5_userlog_call_35084(&local, (char *)0, fmt); /* .lst +0xe..+0x14: r0=sp+4; r1=0; r2=fmt; bare −600 → 0x1E35084 */
}
/* Device-side NON_MATCHING draft of FUN_01e352e4 (Gate A 16 @0x1E352E4 AUTHORITATIVE) —
 * stack-local dst; end=dst+remain; call helper @0x1E35084. msg live-in (varargs body unmodeled). INCLUDE_ASM keep. */
int tk5_userlog_fmt_352e4(char *dst, int remain, const char *msg)
{
    char *local = dst; /* .lst +0x4: [sp]=r0 */
    char *end = (char *)((uintptr_t)dst + (uintptr_t)(uint32_t)remain); /* .lst +0x6: r1+=r0 */

    return tk5_userlog_call_35084(&local, end, msg); /* .lst +0x8 r0=sp; +0xa bare −620 → 0x1E35084 */
}
void     tk5_userlog_call_040ba(uint32_t v); /* .lst +0x70 bare → VA 0x1E040BA size=12 */
void     tk5_userlog_call_040c6(uint32_t handle, uint32_t off); /* .lst +0x8e/+0xd2 bare → VA 0x1E040C6 size=58 */
uint32_t tk5_userlog_fatfs_seek_343fe(uint32_t handle, uint32_t off, uint32_t whence); /* .lst +0x98/+0xb2/+0xf0 81f3 → VA 0x1E343FE size=76 */
uint32_t tk5_userlog_fatfs_read_343c0(uint32_t handle, void *buf, uint32_t n); /* .lst +0xa8 81f3 → VA 0x1E343C0 size=62 */
uint32_t tk5_userlog_fatfs_write_344d4(uint32_t handle, const void *buf, uint32_t n); /* .lst +0xbc/+0xfe 81f3 → VA 0x1E344D4 size=62 */
/* Device-side NON_MATCHING draft of FUN_01e04106 (Gate A stock_size=84 AUTHORITATIVE @0x1E04106).
 * USERLOG journal init when count==0 (caller 041a0): ROM clear 36B workspace; fatfs
 * 34376(handle,buf); 343ac([buf+8])→cur; loop while [buf+4]!=0: 023ae + flash_mark_bank(2,cur)
 * with chunk-=4096/cur+=4096; seek_343fe(handle,0,0) REUSE; return 0 or -1.
 * Helpers outside Gate A = declare-only local aliases (no #include fatfs). INCLUDE_ASM keep. */
void *   tk5_userlog_rom_memset_02dea(void *dst, int fill, uint32_t n); /* .lst +0x10 98f3 tag 0x302DEA → VA 0x2102DEA ≠0x21028A6 */
uint32_t tk5_userlog_call_34376(uint32_t handle, void *buf); /* .lst +0x18 81f3 next+197204 → VA 0x1E34376 size=54 */
/* Device-side NON_MATCHING draft of FUN_01e343ac (Gate A stock_size=20 @0x1E343AC AUTHORITATIVE) —
 * Adjust v by absolute u32 slots [0x3CB0+264] / [0x3CB0+260]. Fully inline; closed rts. INCLUDE_ASM keep. */
uint32_t tk5_userlog_call_343ac(uint32_t v)
{
    /* .lst +0: r1=0x3CB0; +6: r2=[r1+264]; +a: r1=[r1+260]; +e: r0=r0-r2; +10: r0+=r1; +12 rts */
    return (v - *(volatile uint32_t *)(uintptr_t)(0x3CB0u + 264u))
         + *(volatile uint32_t *)(uintptr_t)(0x3CB0u + 260u);
}
/* FUN_01e023ae Gate A 14 @0x1E023AE: fully inline b[0x1A1F88] |= 64; rts. INCLUDE_ASM keep. */
void tk5_userlog_call_023ae(void)
{
    volatile uint8_t *p = (volatile uint8_t *)(uintptr_t)0x1A1F88u; /* .lst +0: r0=0x1A1F88 */
    *p = (uint8_t)(*p | 64u); /* .lst +6/+8/+a: r1=b[r0]; r1|=64; b[r0]=r1 */
}
uint32_t tk5_userlog_flash_mark_bank_023bc(uint32_t bank, uint32_t mask); /* .lst +0x30 bff3 next-7550 → VA 0x1E023BC; fatfs owns body; no #include */

int tk5_userlog_call_04106(uint32_t handle)
{
    uint8_t buf[36];
    uint32_t *w;
    uint32_t chunk;
    uint32_t cur;

    if (handle == 0u) /* .lst +0x6/+0x8: r4=r0; if r4==0 goto +0x4c */
        return -1; /* .lst +0x4c: r5=-1; +0x4e: r0=r5 */

    w = (uint32_t *)(void *)buf;
    (void)tk5_userlog_rom_memset_02dea(buf, 0, 36u); /* .lst +0xa..+0x10: r5=sp; r1=0; r2=36; r0=r5; ROM @0x2102DEA */
    (void)tk5_userlog_call_34376(handle, buf); /* .lst +0x14..+0x18: r0=r4; r1=r5 → 0x1E34376 */
    chunk = w[1]; /* .lst +0x1c: r6=[sp+4] */
    cur = tk5_userlog_call_343ac(w[2]); /* .lst +0x1e..+0x24: r0=[sp+8]; call → 0x1E343AC; r5=r0 */
    /* .lst +0x26: goto +0x3c (loop test before first body) */
    while (chunk != 0u) { /* .lst +0x3c: if r6!=0 goto +0x28 */
        tk5_userlog_call_023ae(); /* .lst +0x28 → 0x1E023AE */
        (void)tk5_userlog_flash_mark_bank_023bc(2u, cur); /* .lst +0x2c..+0x30: r0=2; r1=r5 → 0x1E023BC */
        chunk -= 4096u; /* .lst +0x34: r6 += -4096 */
        cur += 4096u;   /* .lst +0x38: r5 += 4096 */
    }
    /* .lst +0x3e..+0x42: r1=0; r2=0; r5=0 */
    (void)tk5_userlog_fatfs_seek_343fe(handle, 0u, 0u); /* .lst +0x44..+0x46: r0=r4; 81f3 → 0x1E343FE REUSE */
    return 0; /* .lst +0x4e: r0=r5 (0) */
}

void     tk5_userlog_call_0418c(void); /* .lst +0x10c bare → VA 0x1E0418C size=20 */
uint32_t tk5_userlog_call_0415a(uint32_t v); /* .lst +0x110 bare → VA 0x1E0415A size=6 */

uint32_t tk5_userlog_call_041a0(const char *msg)
{
    volatile uint32_t *st = (volatile uint32_t *)(uintptr_t)0x38B0u;
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x29D8u;
    uint32_t handle;
    uint32_t ts;
    uint8_t cal[8];
    char rec[208]; /* Gate A sp+=-208 workspace; soft uses subset */
    int ts_len;
    int pay_len;
    int rec_len;
    uint32_t count;
    uint32_t off;
    uint8_t chunk[128];

    handle = *(volatile uint32_t *)(uintptr_t)((uintptr_t)st + 328u); /* .lst +0x8/+0xe: r6=0x38B0; r0=[r6+328] */
    if (handle == 0u) /* .lst +0x12: if r0==0 goto epilogue */
        return 0u;

    tk5_userlog_call_0408e(); /* .lst +0x14 → 0x1E0408E */
    ts = tk5_userlog_call_04076(); /* .lst +0x16 → 0x1E04076 */
    tk5_userlog_call_03d44(cal, ts); /* .lst +0x1a/+0x1e: r0=sp+136; r1=ts → 0x1E03D44 */
    /* .lst +0x20: [sp+144]=ts — soft keeps ts local; fmt side-effects unmodeled */

    ts_len = tk5_userlog_fmt_352c6(rec + 4, (const char *)(uintptr_t)0x1E36BAAu, 1u, 20u, 1u);
    /* .lst +0x28..+0x36: r0=sp+148; r1=lit; r2=1; r3=20; [sp]=1; 81f3 → 0x1E352C6 */
    pay_len = tk5_userlog_fmt_352e4(rec + 4 + ts_len, 59 - ts_len, msg);
    /* .lst +0x3a..+0x4c: r5=ts_len; remain=59-r5; dst=sp+148+ts_len; r2=msg; 81f3 → 0x1E352E4 */

    if (tk5_userlog_magic_gate() == 0) /* .lst +0x52 bare → 0x1E040AE REUSE; +0x54 if r0==0 */
        return 0u;
    if (*(volatile uint8_t *)(uintptr_t)(0x4240u + 233u) != 0u) /* .lst +0x56/+0x5c/+0x60: b[0x4240+233] */
        return (uint32_t)*(volatile uint8_t *)(uintptr_t)(0x4240u + 233u);

    /* .lst +0x6c/+0x6e: rec_len = pay_len + ts_len + 5; cap 63 */
    rec_len = pay_len + ts_len + 5;
    tk5_userlog_call_040ba(*(volatile uint32_t *)(uintptr_t)((uintptr_t)base + 340u)); /* .lst +0x68/+0x70 → 0x1E040BA */
    if (rec_len > 63) /* .lst +0x72/+0x76: ifs r9<63 else r9=63 */
        rec_len = 63;
    rec[rec_len] = 0; /* .lst +0x7c/+0x80: b[sp+144+r9]=0 */

    count = *(volatile uint32_t *)(uintptr_t)((uintptr_t)base + 336u); /* .lst +0x78: [r8+336] = uRam00002b28 */
    if (count >= 0x80u) { /* .lst +0x84: if r1<128 goto +0xDC */
        tk5_userlog_call_040c6(handle, 0u); /* .lst +0x88/+0x8e → 0x1E040C6 */
        for (off = 0u; off != 0x1000u; off += 0x80u) { /* .lst +0x92..+0xc8 loop */
            (void)tk5_userlog_fatfs_seek_343fe(handle, off + 0x1000u, 0u); /* .lst +0x92/+0x98 */
            (void)tk5_userlog_fatfs_read_343c0(handle, chunk, 128u); /* .lst +0xa2/+0xa8 */
            (void)tk5_userlog_fatfs_seek_343fe(handle, off, 0u); /* .lst +0xae/+0xb2 */
            (void)tk5_userlog_fatfs_write_344d4(handle, chunk, 128u); /* .lst +0xb6/+0xbc */
        }
        tk5_userlog_call_040c6(handle, 0x1000u); /* .lst +0xce/+0xd2 → 0x1E040C6 */
        *(volatile uint32_t *)(uintptr_t)((uintptr_t)base + 336u) = 0x40u; /* .lst +0xd4/+0xd6 */
        count = 0x40u;
    } else if (count == 0u) { /* .lst +0xdc: if r1!=0 goto +0xE8 */
        tk5_userlog_call_04106(handle); /* .lst +0xde/+0xe2 → 0x1E04106 */
        count = *(volatile uint32_t *)(uintptr_t)((uintptr_t)base + 336u);
    }

    (void)tk5_userlog_fatfs_seek_343fe(handle, count << 6, 0u); /* .lst +0xe8/+0xec/+0xf0 → 0x1E343FE */
    (void)tk5_userlog_fatfs_write_344d4(handle, rec, (uint32_t)(rec_len + 1)); /* .lst +0xf4/+0xfe → 0x1E344D4 */
    *(volatile uint32_t *)(uintptr_t)((uintptr_t)base + 336u) = count + 1u; /* .lst +0x102/+0x10a */
    tk5_userlog_call_0418c(); /* .lst +0x10c → 0x1E0418C */
    return tk5_userlog_call_0415a(*(volatile uint32_t *)(uintptr_t)((uintptr_t)base + 340u));
    /* .lst +0x10e/+0x110 → 0x1E0415A; r0 live at rts */
}

/* Device-side draft of FUN_01e047fc (Gate A stock_size=18 AUTHORITATIVE @0x1E047FC).
 * Log lit 0x1E36BCD then *flag_obj=1. Helper @0x1E041A0 deepened above. INCLUDE_ASM keep. */
void tk5_userlog_flag_set_047fc(uint8_t *flag_obj)
{
    (void)tk5_userlog_call_041a0((const char *)(uintptr_t)0x1E36BCDu); /* .lst +0x0/+0x8: r0=lit; call → 0x1E041A0 */
    *flag_obj = 1u;                                              /* .lst +0xa/+0xc: r0=1; b[r4+0]=r0 */
}

/* Device-side draft of FUN_01e0464a (Gate A stock_size=32 AUTHORITATIVE @0x1E0464A).
 * Magic gate @0x1E040AE (reuse tk5_userlog_magic_gate); if gated off → epilogue.
 * Else r4=0x2EE8; ROM memset 98 f3 tag 0x3028A6 → VA 0x21028A6 (dst=r4, fill=0, n=20);
 * then locked_op(33, r4, 20) @0x1E04164 — local declare-only alias (fatfs owns
 * tk5_fatfs_locked_op body; do NOT #include fatfs_fw.h). INCLUDE_ASM keep. */
void *tk5_userlog_rom_memset_028a6(void *dst, int fill, uint32_t n); /* .lst +0x12: 98 f3 tag 0x3028A6 → VA 0x21028A6 */
uint32_t tk5_userlog_call_04164(uint32_t a0, uint32_t a1, uint32_t a2); /* FUN_01e04164 @0x1E04164; fatfs owns body */

void tk5_userlog_buf_fill_0464a(void)
{
    uint32_t buf = 0x2EE8u;

    if (tk5_userlog_magic_gate() == 0) /* .lst +0x2: call → 0x1E040AE; +0x4: if r0==0 goto epilogue */
        return;
    /* .lst +0x6: r4=0x2EE8 */
    (void)tk5_userlog_rom_memset_028a6((void *)(uintptr_t)buf, 0, 20u); /* .lst +0xc..+0x12: r1=0; r2=20; r0=r4; ROM @0x21028A6 */
    (void)tk5_userlog_call_04164(33u, buf, 20u); /* .lst +0x16..+0x1c: r0=33; r2=20; r1=r4; call → 0x1E04164 */
}

/* Device-side NON_MATCHING draft of FUN_01e34f22 (Gate A stock_size=30 @0x1E34F22 AUTHORITATIVE).
 * Cursor byte-put: null obj → 1; lim==0 → store; else if cursor>=lim → 0; else store byte,
 * bump [obj] cursor, return 1. Zero-call; closed {pc,r4}. INCLUDE_ASM keep. */
uint32_t tk5_userlog_buf_put_34f22(void *obj, uint32_t lim, uint32_t byte)
{
    uint8_t *cur;
    uint32_t ok = 1u; /* .lst +0x2: r3=1 */

    if (obj == 0) /* .lst +0x4: if r0==0 goto +0x1a */
        return ok;
    cur = *(uint8_t **)obj; /* .lst +0x6: r4=[r0+0] */
    if (lim != 0) { /* .lst +0x8: if r1==0 goto +0x10 store */
        ok = 0u; /* .lst +0xa: r3=0 */
        if ((uint32_t)(uintptr_t)cur >= lim) /* .lst +0xc: if r4>=r1 goto +0x1a */
            return ok;
    }
    *cur = (uint8_t)byte; /* .lst +0x10: b[r4+0]=r2 */
    *(uint8_t **)obj = (uint8_t *)((uintptr_t)cur + 1u); /* .lst +0x12..+0x16: [r0]=[r0]+1 */
    return 1u; /* .lst +0x18/+0x1a: r3=1; r0=r3 */
}

/* Device-side NON_MATCHING draft of FUN_01e3402e (Gate A stock_size=82 AUTHORITATIVE @0x1E3402E).
 * Align live-in obj and obj+36 to 4-byte boundaries, then wire circular list
 * fields + store len. Fully inline zero-call; {pc,r6-r4} @+0x50. INCLUDE_ASM keep. */
void tk5_userlog_obj_arena_init_402e(void *obj, uint32_t len)
{
    uintptr_t base = (uintptr_t)obj; /* .lst +0x2: r2=r0 */
    uint32_t pad = 4u - (uint32_t)(base & 3u); /* .lst +0x4..+0x8 */
    uintptr_t aligned;
    uintptr_t mid;
    uint32_t mid_pad;
    uint32_t rem;

    if ((base & 3u) == 0u) /* .lst +0xe: if ((r2&3)!=0) skip; else r0=0 */
        pad = 0u; /* .lst +0x14 */
    aligned = base + pad; /* .lst +0x16: r0+=r2 */
    mid = aligned + 36u; /* .lst +0x18: r4=r0+36 */
    mid_pad = 0u; /* .lst +0x24: r5=0 */
    if ((mid & 3u) != 0u) /* .lst +0x26: if ((r4&3)==0) skip */
        mid_pad = 4u - (uint32_t)(mid & 3u); /* .lst +0x1c..+0x20/+0x2c */
    mid += mid_pad; /* .lst +0x2e */
    rem = (uint32_t)((base + len) - mid); /* .lst +0x30..+0x32: r2+=r1; r2-=r4 */
    *(volatile uint32_t *)(mid + 8u) = rem; /* .lst +0x34 */
    *(volatile uint8_t *)(aligned + 20u) = 4u; /* .lst +0x36..+0x38 */
    *(volatile uint16_t *)(aligned + 22u) = 0u; /* .lst +0x3a */
    *(volatile uint32_t *)(aligned + 28u) = 0u; /* .lst +0x3c */
    *(volatile uint32_t *)(aligned + 24u) = len; /* .lst +0x3e */
    *(volatile uint32_t *)(aligned + 16u) = 0u; /* .lst +0x40 */
    *(volatile uintptr_t *)(aligned + 0u) = aligned; /* .lst +0x42 */
    *(volatile uintptr_t *)(aligned + 4u) = aligned; /* .lst +0x44 */
    *(volatile uintptr_t *)(aligned + 12u) = mid; /* .lst +0x46 */
    *(volatile uintptr_t *)(mid + 0u) = aligned + 8u; /* .lst +0x48..+0x4a */
    *(volatile uintptr_t *)(mid + 4u) = aligned + 8u; /* .lst +0x4c */
    *(volatile uintptr_t *)(aligned + 8u) = mid; /* .lst +0x4e */
}
