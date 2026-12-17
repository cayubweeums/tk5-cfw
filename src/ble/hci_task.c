/* TK5 JieLi BT Controller HCI Task & Varargs Event Builders
 * (Slice 1 of asm/reloc/30_text2_tu01.S).
 *
 * Dissolves 7 gates:
 *   fn_01e3cb88, fn_01e3cbc6, fn_01e3cc14, fn_01e3cc78,
 *   fn_01e3cd02, fn_01e3cd30, fn_01e3cd3e.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External rodata ("btctrler" from asm/reloc/20_rodata.S) */
extern const char ro_01e378b4[];

/* External C / asm callees */
extern void     fn_0200587e(void);
extern void     fn_01e033e6(uint32_t msg_type);
extern int32_t  fn_01e15546(uint8_t *buf, const char *fmt, va_list ap);
extern uint8_t *fn_01e156d8(void *pool, uint32_t size);
extern uint32_t fn_01e157ac(uint8_t *base, uint32_t off);
extern void     fn_01e157ba(void *buf);
extern void     fn_01e157e4(void *node);
extern void     fn_01e158aa(void *list_head);
extern void     fn_01e2f642(uint32_t kind, uint32_t arg1, uint32_t arg2);
extern void     fn_01e3b2fa(void);
extern void     fn_01e3c8a8(void);
extern void     fn_01e3fba4(void);
extern void     fn_01e3fca6(void);
extern uint32_t fn_01e3fd54(uint32_t key);
extern void     fn_01e420e0(void *msg_args);
extern void     fn_01e422c0(uint8_t *packet);

/* Forward declaration for packet handler registration */
void fn_01e3cd3e(uint32_t packet_type, uint8_t *packet, uint32_t size);

/* HCI H4 transport ops vtable (pointed to by *(void **)g_ram_4e70) */
typedef struct hci_transport_ops {
    const char *name;                                                        /* +0  */
    void (*init)(const void *config);                                        /* +4  */
    int  (*open)(void);                                                      /* +8  */
    int  (*close)(void);                                                     /* +12 */
    void (*register_packet_handler)(void (*handler)(uint32_t, uint8_t *,
                                                    uint32_t));              /* +16 */
    int  (*can_send_packet_now)(uint32_t packet_type);                       /* +20 */
    int  (*send_packet)(uint32_t packet_type, uint8_t *packet, uint32_t sz); /* +24 */
} hci_transport_ops_t;

/* sub_01e3cb88 (30_text2_tu01.S:8) — btctrler RF + HCI transport + LL init */
void fn_01e3cb88(void)
{
    fn_01e3b2fa();

    hci_transport_ops_t **ops_slot = (hci_transport_ops_t **)(void *)g_ram_4e70;
    hci_transport_ops_t *ops = *ops_slot;

    void **list_head = (void **)(void *)g_ram_154c;
    list_head[0] = g_ram_154c;
    list_head[1] = g_ram_154c;

    if (ops != NULL) {
        if (ops->init != NULL) {
            ops->init(NULL);
            ops = *ops_slot;
        }
        if (ops->open != NULL) {
            (void)ops->open();
            ops = *ops_slot;
        }
        if (ops->register_packet_handler != NULL) {
            ops->register_packet_handler(fn_01e3cd3e);
        }
    }

    fn_01e3fca6();
}

/* sub_01e3cbc6 (30_text2_tu01.S:41) — variadic HCI event packet builder */
void fn_01e3cbc6(uint32_t event_code, const char *format, ...)
{
    uint8_t buf[516];
    va_list ap;

    buf[0] = (uint8_t)event_code;
    va_start(ap, format);
    int32_t len = fn_01e15546(&buf[2], format, ap);
    va_end(ap);

    if (len >= 256) {
        fn_0200587e();
    }

    buf[1] = (uint8_t)len;
    hci_transport_ops_t *ops = *(hci_transport_ops_t **)(void *)g_ram_4e70;
    if (ops != NULL && ops->send_packet != NULL) {
        (void)ops->send_packet(4u, buf, (uint32_t)buf[1] + 2u);
    }
}

/* sub_01e3cc14 (30_text2_tu01.S:77) — variadic HCI Command Complete builder */
void fn_01e3cc14(uint32_t opcode, const char *format, ...)
{
    uint8_t buf[516];
    va_list ap;

    buf[0] = 14u;
    va_start(ap, format);
    int32_t len = fn_01e15546(&buf[5], format, ap);
    va_end(ap);

    if (len >= 256) {
        fn_0200587e();
    }

    buf[1] = (uint8_t)(len + 3);
    buf[2] = 1u;
    buf[3] = (uint8_t)opcode;
    buf[4] = (uint8_t)(opcode >> 8);

    hci_transport_ops_t *ops = *(hci_transport_ops_t **)(void *)g_ram_4e70;
    if (ops != NULL && ops->send_packet != NULL) {
        (void)ops->send_packet(4u, buf, (uint32_t)buf[1] + 2u);
    }
}

/* sub_01e3cc78 (30_text2_tu01.S:121) — btctrler main task loop */
void fn_01e3cc78(void *arg)
{
    (void)arg;
    int msg[14];

    fn_01e3cb88();

    for (;;) {
        if (rom_os_taskq_pend(NULL, msg, 14) != 13) {
            continue;
        }

        switch ((uint32_t)msg[0]) {
        case 4194310u:
            fn_01e420e0(&msg[1]);
            break;
        case 4194312u:
        case 4194313u:
        case 4194314u:
        case 4194315u:
            if (*(const uint32_t *)(const void *)g_ram_1548 != 0u) {
                fn_01e033e6((uint32_t)msg[0]);
            }
            break;
        case 4194316u:
            (void)rom_os_sem_post((void *)(uintptr_t)msg[1]);
            break;
        case 4194317u: {
            hci_transport_ops_t *ops = *(hci_transport_ops_t **)(void *)g_ram_4e70;
            (void)ops->close();
            fn_01e3fba4();
            fn_01e3c8a8();
            (void)rom_os_sem_post((void *)(uintptr_t)msg[1]);
            rom_os_time_dly(20u);
            break;
        }
        default:
            break;
        }

        fn_01e158aa(g_ram_154c);
    }
}

/* sub_01e3cd02 (30_text2_tu01.S:209) — wake btctrler taskq */
uint32_t fn_01e3cd02(void)
{
    (void)rom_os_taskq_post_type(ro_01e378b4, 255, 0, NULL);
    return 0u;
}

/* sub_01e3cd30 (30_text2_tu01.S:269) — H4 transport send_packet callback */
uint32_t fn_01e3cd30(uint32_t packet_type, void *packet, uint32_t size)
{
    fn_01e2f642(packet_type & 0xFFu, (uint32_t)(uintptr_t)packet,
                size & 0xFFFFu);
    return 0u;
}

/* sub_01e3cd3e (30_text2_tu01.S:282) — H4 transport incoming packet handler */
void fn_01e3cd3e(uint32_t packet_type, uint8_t *packet, uint32_t size)
{
    if (packet_type == 1u) {
        if ((int32_t)size >= 255) {
            fn_0200587e();
        }
        uint8_t *rx_ctx = g_ram_4e78;
        void *pool = *(void **)(void *)(rx_ctx + 8u);
        uint8_t *buf = fn_01e156d8(pool, size + 2u);
        if (buf == NULL) {
            return;
        }
        *(uint16_t *)(void *)buf = (uint16_t)size;
        rom_memcpy(buf + 2u, packet, size);
        fn_01e157ba(buf);
        fn_01e157e4(rx_ctx + 24u);
    } else if (packet_type == 2u) {
        uint32_t hdr = fn_01e157ac(packet, 0u);
        if (fn_01e3fd54(hdr & 0xFFFF0FFFu) != 0u) {
            fn_01e422c0(packet);
        }
    }
}

#else
typedef int tk5_ble_hci_task_host_stub_t;
#endif /* !TK5_HOST_TEST */
