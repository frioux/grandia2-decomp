#include "common.h"

/* Writes the map's number as four hex digits. */
s32 FieldMapName(s32 map, s8 *name) {
    s32 shift = 12;
    s32 i = 3;

    do {
        s32 digit = (map >> shift) & 0xF;

        if (digit >= 10) {
            *name = digit + 'A' - 10;
        } else {
            *name = digit + '0';
        }
        name++;
        i--;
        shift -= 4;
    } while (i >= 0);
    *name = 0;
    return 1;
}
