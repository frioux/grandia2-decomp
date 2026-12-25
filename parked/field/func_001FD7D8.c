/* whether a map exists: the disc reloads the list pointer every iteration. */
#include "common.h"

typedef struct  {
    s32 count;
    s32 maps[1];
} MapList;
extern MapList *gFieldMapList;

s32 func_001FD7D8(u16 map) {
    s32 i;
    s32 temp_new;
    for (i = 0; i < temp_new; i++) {
        if (gFieldMapList->maps[i] == map) {
            return 1;
        }
    }
    return 0;
    temp_new = gFieldMapList->count;
}
