/* AC632N RAM-resident .data_code 20-byte D2AC footer (lifted from 51_data_code_footer.S). */
#include <stdint.h>

#ifndef TK5_HOST_TEST

extern const uint8_t fn_01e2f604[];
extern const uint8_t fn_01e426f6[];
extern const uint8_t ro_01e378a8[];

/* ===== Section .data_code_footer ===== */
const void * const __data_code_footer[5] __attribute__((section(".data_code_footer"), aligned(1), used)) = {(const void *)(uintptr_t)0x123b8e51u, (const void *)(fn_01e2f604), (const void *)(ro_01e378a8), (const void *)(uintptr_t)0x43413244u, (const void *)(fn_01e426f6)};

#endif /* !TK5_HOST_TEST */
