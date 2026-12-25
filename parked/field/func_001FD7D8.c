/* whether a map exists. Near: the disc reloads the list pointer every iteration. */
#include "common.h"

typedef struct {
    s32 count;
    s32 maps[1];
} MapList;

extern MapList *gFieldMapList;

s32 func_001FD7D8(u16 map) {
    s32 i;

//{
    for (i = 0; i < gFieldMapList->count; i++) {
        if (gFieldMapList->maps[i] == map) {
            return 1;
        }
    }
    return 0;
//|
    for (i = 0; i < gFieldMapList->count; i++) {
        MapList *list = gFieldMapList;

        if (list->maps[i] == map) {
            return 1;
        }
    }
    return 0;
//|
    i = 0;
    while (i < gFieldMapList->count) {
        if (gFieldMapList->maps[i] == map) {
            return 1;
        }
        i++;
    }
    return 0;
//|
    i = 0;
    if (gFieldMapList->count > 0) {
        do {
            if (gFieldMapList->maps[i] == map) {
                return 1;
            }
            i++;
        } while (i < gFieldMapList->count);
    }
    return 0;
//|
    for (i = 0; i < (*(MapList **) 0x239490)->count; i++) {
        if ((*(MapList **) 0x239490)->maps[i] == map) {
            return 1;
        }
    }
    return 0;
//}
}
