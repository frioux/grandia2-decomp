#include "common.h"

typedef struct MapList {
    s32 count;
    u32 ids[1];
} MapList;

extern MapList *gFieldMapList;

u32 FieldMapListNearest(u32 map) {
    s32 n = gFieldMapList->count;
    s32 i;

    for (i = 0; i < n; i++) {
        u32 id = gFieldMapList->ids[i];
        if (id >= map) {
            if (id == map) {
                return id;
            }
            if (i == 0) {
                return id;
            }
            id = gFieldMapList->ids[i - 1];
            if ((id & 0xFF00) == (map & 0xFF00)) {
                return id;
            }
            if (i < n - 1) {
                return id;
            }
            return gFieldMapList->ids[i + 1];
        }
    }
    return gFieldMapList->ids[n - 1];
}
