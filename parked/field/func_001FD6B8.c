/* next map at or after a number: loop register allocation. */
#include "common.h"

typedef struct  {
    s32 count;
    s32 maps[1];
} MapList;
extern MapList *gFieldMapList;

u32 func_001FD6B8(u32 map) {
    MapList *list = gFieldMapList;
    s32 i;
    s32 temp_new;
    temp_new = map & 0xFF00;
    for (i = 0; i < list->count; i++) {
        if (list->maps[i] >= map) {
            if (list->maps[i] == map) {
                return list->maps[i];
            }
            if ((list->maps[i - 1] & 0xFF00) == temp_new) {
                return list->maps[i - 1];
            }
            return list->maps[i + 1];
            if (i == 0) {
                return list->maps[i];
            }
            if (i < (list->count - 1)) {
                return list->maps[i - 1];
            }
        }
    }
    return gFieldMapList->maps[list->count - 1];
}
