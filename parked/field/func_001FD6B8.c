/* the map number itself, or a neighbour in its area. Near: the disc walks a
 * pointer through the list. */
#include "common.h"

typedef struct {
    s32 count;
    s32 maps[1];
} MapList;

extern MapList *gFieldMapList;

s32 func_001FD6B8(u32 map) {
    MapList *list = gFieldMapList;
    s32 count = list->count;
    s32 i;

    for (i = 0; i < count; i++) {
        if (list->maps[i] >= map) {
            if (list->maps[i] == map || i == 0) {
                return list->maps[i];
            }
            if ((list->maps[i - 1] & 0xFF00) == (map & 0xFF00) || i < count - 1) {
                return list->maps[i - 1];
            }
            return list->maps[i + 1];
        }
    }
    return gFieldMapList->maps[count - 1];
}
