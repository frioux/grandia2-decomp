#include "common.h"

extern s32 D_246BF8[];
extern s32 *D_00246C0C;
extern void MenuDrawItemName(s32 handle, s32 n);

void func_001C3DC0(s32 first, s32 group) {
    s32 i;
    s32 end;
    s32 n;

    if (group != 5) {
        end = D_246BF8[group];
        if (end >= first + 6) {
            end = first + 6;
        }
        n = 0;
        for (i = first; i < end; i++) {
            MenuDrawItemName(D_00246C0C[group * 0x100 + i], 3 + n++);
        }
    }
}
