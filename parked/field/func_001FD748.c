/* index of a map number: loop register allocation. */
#include "common.h"

typedef struct  {
    s32 count;
    s32 maps[1];
} MapList;
extern MapList *gFieldMapList;

s32 func_001FD748(u32 map) {
    MapList *list = gFieldMapList;
    s32 i;
    s32 temp_new;
    for (i = 0; i < list->count; i++) {
        if (list->maps[i] >= map) {
            if (list->maps[i] == map) {
                return i;
            }
            if ((list->maps[temp_new] & 0xFF00) == (map & 0xFF00)) {
                return temp_new;
            }
            if (i < (list->count - 1)) {
                return i + 1;
            }
            return i;
            if (i == 0) {
                return 0;
            }
        }
    }
    return list->count - 1;
    temp_new = i - 1;
}
