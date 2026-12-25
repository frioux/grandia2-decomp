/* parked, score 2315: the hex-dump loop keeps other registers */
#include "common.h"
#include "field_debug.h"

extern s32 D_00236B14; /* address shown, within the low 16 MB */
extern s32 D_00245A24; /* digit being changed */
extern char *D_00245A28;
extern char *D_0023A3D4;

/* "MEMORY": a hex and character dump, 24 lines of 8 bytes. The address is the
 * Dreamcast's main RAM. */
void DebugMemoryPage(void) {
    u8 *p;
    s32 i;

    D_00245A28 = D_0023A3D4;
    DebugPuts(0xA0002, STR_0023DA70);
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x40) {
            D_00245A24 -= 1;
        }
        if (gFieldPad->pressed & 0x80) {
            D_00245A24 += 1;
        }
        if (D_00245A24 >= 5) {
            D_00245A24 = 0;
        }
        if (D_00245A24 < 0) {
            D_00245A24 = 4;
        }
        D_00236B14 += (0x10 << ((4 - D_00245A24) * 4)) * ({ s32 d = (gFieldPad->pressed & 0x10) != 0; if (gFieldPad->pressed & 0x20) d = -1; d; });
    }
    D_00236B14 &= 0xFFFFFF;
    p = (u8 *)(D_00236B14 | 0x8C000000);
    for (i = 0; i < 24; i++) {
        char *s = D_00245A28 + i * 0x680;
        u8 *q;
        s32 j;

        for (q = p; q < p + 8; q++) {
            u8 byte = *q;
            u32 high = byte >> 4;
            s32 low = (s8)byte & 0xF;
            *s++ = ' ';
            if (high >= 10) {
                *s++ = high + 'A' - 10;
            } else {
                *s++ = high + '0';
            }
            if (low >= 10) {
                *s++ = low + 'A' - 10;
            } else {
                *s++ = low + '0';
            }
        }
        *s++ = ' ';
        for (j = 0; j < 8; j++) {
            *s++ = *p++;
        }
        *s = 0;
    }
    DebugPuts(((D_00245A24 + 0xB) << 16) | 3, STR_0023DA78);
    DebugPrintf(0x20004, STR_0023DA80, D_00236B14);
    DebugPuts(0x10006, STR_0023DA50);
    for (i = 0; i < 24; i++) {
        DebugPrintf((i + 7) | 0x10000, STR_0023DA90, D_00236B14 + i * 8, D_00245A28 + i * 0x680);
    }
}
