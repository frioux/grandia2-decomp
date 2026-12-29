#include "common.h"

typedef struct {
    s32 unk0[2];
    s32 value;
} I;
typedef struct {
    I *items;
    u32 count;
} L;
extern L *njCurrentTexList;

s32 thTexListGetNum(u32 n) {
    L *list = njCurrentTexList;

    /* one shared "return 0" in front of the body, as on the disc */
    if (list == 0) {
    none:
        return 0;
    }
    if (n >= list->count) {
        goto none;
    }
    return list->items[n].value;
}
