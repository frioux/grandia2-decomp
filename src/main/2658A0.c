#include "common.h"

extern void thPolygonEntryDraw(s32);

void thPolygonEntriesDraw(s32 *items, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        thPolygonEntryDraw(items[i]);
    }
}
