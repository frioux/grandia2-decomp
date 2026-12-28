#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0xC];
} Item17B830;

typedef struct {
    u8 unk0[0x2C];
} Tex17B830;

typedef struct {
    Item17B830 *items;
    s32 count;
} List17B830;

extern Item17B830 D_00189EC0[];
extern List17B830 titleTextTexList;
extern u8 *D_0018BA88;
extern s32 func_0017B390();
extern s32 func_00184F48();
extern s32 func_00184FC0();
extern s32 func_00185008();
extern u8 *func_00185278();
extern s32 func_001852A0();

void func_0017B830(void) {
    Tex17B830 tex[8];
    s32 file = func_00184F48(0xA0, 0xB);
    s32 sectors = (*(s32 (**)(s32))func_00251FD8Slot)(file);
    u8 *p;
    s32 i;

    D_0018BA88 = func_00185278(sectors << 11);
    func_00184FC0(file, sectors, D_0018BA88);
    while (func_00185008(file) != 3) {
    }
    (*(void (**)(s32))func_00251F70Slot)(file);
    p = D_0018BA88;
    p += 4;
    p += *(s32 *)p + 4;
    for (i = 0; i < 7; i++) {
        s32 size;
        s32 flags;
        s16 w;
        s16 h;

        p += 4;
        size = *(s32 *)p;
        p += 4;
        flags = *(s32 *)p;
        p += 4;
        w = *(s16 *)p;
        p += 2;
        h = *(s16 *)p;
        p += 2;
        (*(void (**)(Tex17B830 *, u8 *, s32, s32, s32))njSetTextureInfoSlot)(&tex[i], p, flags | 0x8000, w, h);
        (*(void (**)(Item17B830 *, Tex17B830 *, u32, u32))njSetTextureNameSlot)(&D_00189EC0[i], &tex[i], 0x8B000000 + i, 0x40800000);
        p += size - 8;
    }
    titleTextTexList.items = D_00189EC0;
    titleTextTexList.count = 7;
    func_0017B390(&titleTextTexList);
    func_001852A0(D_0018BA88);
}
