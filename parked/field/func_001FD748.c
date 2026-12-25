/* index of a map number (or of the next one in its area). Near: the disc walks a
 * pointer through the list. */
#include "common.h"

typedef struct {
    s32 count;
    s32 maps[1];
} MapList;

extern MapList *gFieldMapList;

s32 func_001FD748(u32 map) {
    MapList *list = gFieldMapList;
    s32 i;

    for (i = 0; i < list->count; i++) {
        if (list->maps[i] >= map) {
            if (list->maps[i] == map) {
                return i;
            }
            if (i == 0) {
                return 0;
            }
            if ((list->maps[i - 1] & 0xFF00) == (map & 0xFF00)) {
                return i - 1;
            }
            if (i < list->count - 1) {
                return i + 1;
            }
            return i;
        }
    }
    return list->count - 1;
}
