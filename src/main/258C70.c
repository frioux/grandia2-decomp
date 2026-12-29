#include "common.h"

extern s32 thTexMemListFind(s32);
extern void __th_PolygonEntry(s32, s32, s32, s32, s32);

void njDrawTexture(s32 a, s32 b, s32 id, s32 c) {
    s32 entry = thTexMemListFind(id);

    if (entry != 0) {
        __th_PolygonEntry(entry, 2, a, b, c != 0 ? 2 : 0);
    }
}
