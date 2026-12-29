#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0xC];
} Item17E098;

typedef struct {
    u8 unk0[0x2C];
} Tex17E098;

typedef struct {
    Item17E098 *items;
    s32 count;
} List17E098;

extern Item17E098 D_00189EC0[];
extern List17E098 titleTextTexList;
extern Tex17E098 D_0018ADD8[];
extern s32 titleTextWork;
extern s32 D_0018C8F0[];
extern s32 func_0017B390();
extern void func_0017EB20();
extern s32 func_0017F1C0();

void func_0017E098(s32 which) {
    s32 i;

    func_0017F1C0(titleTextWork, 0xFFFF, 0x8000);
    for (i = 0; i < 5; i++) {
        (*(void (**)(Tex17E098 *, s32, s32, s32, s32))njSetTextureInfoSlot)(&D_0018ADD8[i], titleTextWork, 0x8902, 0x400, 0x20);
        (*(void (**)(Item17E098 *, Tex17E098 *, u32, u32))njSetTextureNameSlot)(&D_00189EC0[i], &D_0018ADD8[i], 0x8C000000 + i, 0x40800000);
    }
    titleTextTexList.items = D_00189EC0;
    titleTextTexList.count = 5;
    func_0017B390(&titleTextTexList);
    func_0017EB20(D_0018C8F0[which * 4], &titleTextTexList, 0, 0x400);
    func_0017EB20(D_0018C8F0[which * 4 + 1], &titleTextTexList, 1, 0x400);
    func_0017EB20(D_0018C8F0[which * 4 + 2], &titleTextTexList, 2, 0x400);
    func_0017EB20(D_0018C8F0[which * 4 + 3], &titleTextTexList, 3, 0x400);
    func_0017EB20(D_0018C8F0[8], &titleTextTexList, 4, 0x400);
}
