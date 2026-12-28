/* index of a map number (or of the next one in its area). Near: the disc walks a
 * pointer through the list. */
#include "common.h"

typedef struct {
    s32 count;
    s32 maps[1];
} MapList;

extern MapList *gFieldMapList;

s32 func_001FD748(u32 map) {
//P
    s32 i;
    s32 count;
    s32 *maps;
//E

    count = gFieldMapList->count;
    for (i = 0; i < count; i++) {
        maps = gFieldMapList->maps;
        if (maps[i] >= map) {
            if (gFieldMapList->maps[i] == map) {
                return i;
            }
            if (i == 0) {
//{
                if (1) {
                }
//|
//}
                return 0;
            }
            if ((gFieldMapList->maps[i - 1] & 0xFF00) == (map & 0xFF00)) {
                return i - 1;
            }
            if (i < count - 1) {
                return i + 1;
            }
            return i;
        }
    }
    return count - 1;
}
