/* parked, score 475: the constant 0x680 and the string address halves sit in other
 * registers in the dump loop. */
#include "common.h"
#include "field_debug.h"

extern s32 D_00236B14; /* address shown, within the low 16 MB */
extern s32 D_00245A24; /* digit being changed */
extern char *D_00245A28;
extern char D_0023DA50[];
extern char *gFieldWorkBuffer;

/* "MEMORY": a hex and character dump, 24 lines of 8 bytes. The address is the
 * Dreamcast's main RAM. */
void DebugMemoryPage(void) {
    s32 p;
    s32 i;

    D_00245A28 = gFieldWorkBuffer;
    njPrintC(0xA0002, STR_0023DA70);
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
        D_00236B14 += (0x10 << ((4 - D_00245A24) * 4)) * ({ s32 d = 0; if (gFieldPad->pressed & 0x10) d = 1; if (gFieldPad->pressed & 0x20) d = -1; d; });
    }
    D_00236B14 &= 0xFFFFFF;
    p = D_00236B14 | 0x8C000000;
    for (i = 0; i < 24; i++) {
        char *s = D_00245A28 + i * 0x680;
        s32 q;
        s32 j;

        q = p;
        do {
            s8 byte = *(u8 *)q;
            s32 high = byte >> 4 & 0xF;
            s32 low;
            *s++ = ' ';
            if (high >= 10) {
                *s++ = high + 'A' - 10;
            } else {
                *s++ = high + '0';
            }
            low = byte & 0xF;
            if (low >= 10) {
                *s++ = low + 'A' - 10;
            } else {
                *s++ = low + '0';
            }
                    q++;
        } while (q < p + 8);
        *s++ = ' ';
        j = 0;
        do {
            *s++ = *(u8 *)p++;
        } while (++j < 8);
        *s = 0;
    }
    njPrintC(((D_00245A24 + 0xB) << 16) | 3, STR_0023DA78);
    njPrint(0x20004, STR_0023DA80, D_00236B14);
    njPrintC(0x10006, D_0023DA50);
    for (i = 0; i < 24; i++) {
        njPrint((i + 7) | 0x10000, STR_0023DA90, D_00236B14 + i * 8, D_00245A28 + i * 0x680);
    }
}
