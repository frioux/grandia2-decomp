#include "common.h"

/* the value of `key` in a table of key and value pairs, 0 if it is not there */
s32 DebugNameOfCode(s32 key, s32 *table, s32 count) {
    s32 i;

    for (i = 0; i < count; i++, table += 2) {
        if (table[0] == key) {
            return table[1];
        }
    }
    return 0;
}
