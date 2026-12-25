#include "common.h"

typedef struct {
    s32 count;
    s32 maps[1];
} MapList;

extern MapList *gFieldMapList;

static inline s32 IsMapAt(MapList *list, s32 index, u16 map) {
    return list->maps[index] == map;
}

/* whether a map is in the list of maps */
s32 func_001FD7D8(s32 map) {
    s32 i;

    for (i = 0; i < gFieldMapList->count; i++) {
        if (IsMapAt(gFieldMapList, i, map)) {
            return 1;
        }
    }
    return 0;
}
