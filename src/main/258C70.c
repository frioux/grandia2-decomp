#include "common.h"

extern s32 func_00273410(s32);
extern void __th_PolygonEntry(s32, s32, s32, s32, s32);

void func_00258C70(s32 a, s32 b, s32 id, s32 c) {
    s32 entry = func_00273410(id);

    if (entry != 0) {
        __th_PolygonEntry(entry, 2, a, b, c != 0 ? 2 : 0);
    }
}
