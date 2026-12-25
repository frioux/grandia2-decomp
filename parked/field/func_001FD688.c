/* map by index: branch layout of the range test. */
#include "common.h"

typedef struct {
    s32 count;
    s32 maps[1];
} MapList;

extern MapList *gFieldMapList;

s32 func_001FD688(s32 i) {
    if (i < 0 || i >= gFieldMapList->count) {
        return -1;
    }
    return gFieldMapList->maps[i];
}
