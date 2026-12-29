#include "common.h"

typedef struct {
    s32 count;
    s32 maps[1];
} MapList;

extern MapList *gFieldMapList;

/* The index of a map number in the list, or of one of the same area near it. */
s32 FieldMapListNearestIndex(u32 map) {
    s32 i;
    s32 v;
    s32 count;
    s32 *maps;

    count = gFieldMapList->count;
    for (i = 0; i < count; i++) {
        maps = gFieldMapList->maps;
        v = maps[i];
        if (v >= map) {
            if (gFieldMapList->maps[i] == map) {
                return i;
            }
            if (i == 0) {
                return 0;
            }
            v = gFieldMapList->maps[i - 1];
            if ((v & 0xFF00) == (map & 0xFF00)) {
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
