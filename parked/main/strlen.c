/* score 3625: the 16 byte and 8 byte aligned scans are laid out differently. */
/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

u32 strlen(const char *str) {
    const char *start = str;
    if ((((u32) str) & 7) == 0) {
        if ((((u32) str) & 15) == 0) {
            const u128 *aligned = (const u128 *) str;
            u128 ones;
            u128 highs;
            u128 word;
            u128 t;
            u64 found;
            do {
            }
            while (0);
            asm("pcpyld %0, %1, %1" : "=r"(ones) : "r"(0x0101010101010101ULL));
            do {
            }
            while (0);
            word = *aligned;
            asm("pcpyld %0, %1, %1" : "=r"(highs) : "r"(0x8080808080808080ULL));
            asm("pcpyud %0, %1, %2\n\tor %0, %0, %1" : "=r"(found) : "r"(t), "r"(ones));
            asm("psubb %0, %1, %2\n\tpnor %1, $0, %1\n\tpand %0, %0, %1\n\tpand %0, %0, %3" : "=r"(t), "+r"(word) : "r"(ones), "r"(highs));
            if (found == 0) {
                aligned++;
                for (;;) {
                    word = *aligned;
                    asm("pnor %1, $0, %0\n\tpsubb %0, %0, %2\n\tpand %0, %0, %1\n\tpand %1, %0, %3" : "+r"(word), "=&r"(t) : "r"(ones), "r"(highs));
                    asm("pcpyud %0, %1, %2\n\tor %0, %0, %1" : "=r"(found) : "r"(t), "r"(found));
                    if (found != 0) {
                        break;
                    }
                    aligned++;
                }
            }
            str = (const char *) aligned;
        } else {
            const u64 *aligned = (const u64 *) str;
            if (((((*aligned) - 0x0101010101010101ULL) & (~(*aligned))) & 0x8080808080808080ULL) == 0) {
                aligned++;
                while (((((*aligned) - 0x0101010101010101ULL) & (~(*aligned))) & 0x8080808080808080ULL) == 0) {
                    aligned++;
                }
            }
            str = (const char *) aligned;
        }
    }
    while (*str) {
        str++;
    }
    return str - start;
}
