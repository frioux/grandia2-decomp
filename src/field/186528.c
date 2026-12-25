#include "common.h"
#include "field_debug.h"

typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    s8 unk4;
    s8 unk5;
    u16 unk6;
} Manager;

typedef struct {
    u8 pad0[0xC];
    Manager *entry;
} ManagerList;

extern s32 D_00236B5C;
extern ManagerList *func_0019C260(void);

void DebugSoMgrPage(void) {
    ManagerList *list;
    s32 i;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236B5C -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236B5C += 1;
        }
        if (D_00236B5C < 0) {
            D_00236B5C = 0;
        }
    }
    i = 0;
    list = func_0019C260();
    DebugPuts(0x20002, STR_0023DEF0);
    for (; i < 32; i++) {
        s32 n;
        Manager *entry;

        if (D_00236B5C + i >= 64) {
            break;
        }
        n = D_00236B5C + i;
        entry = &list->entry[n];
        DebugPrintf((i + 3) | 0x20000, STR_0023DF18, n, list->entry[n].unk0, entry->unk1, list->entry[n].unk2,
                    entry->unk4, entry->unk6, entry->unk5);
    }
}
