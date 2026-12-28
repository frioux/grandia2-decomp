// Parked: score 20. The second shift of the allocation size is not in the delay slot on the disc.
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0xC];
} Item17B688;
typedef struct  {
    u8 unk0[0x2C];
} Tex17B688;
typedef struct  {
    Item17B688 *items;
    s32 count;
} List17B688;
extern Item17B688 D_0018A078[];
extern List17B688 titleTexList;
extern s32 func_0017B390();
extern s32 func_00184F48();
extern s32 func_00184FC0(s32, s32, u8 *);
extern s32 func_00185008();
extern u8 *func_00185278(s32);
extern s32 func_001852A0();

inline int inline_fn(s64 arg0) {
    return 16 * arg0;
}

void func_0017B688(void) {
    u8 *buffers[8];
    Tex17B688 tex[8];
    s32 i;
    for (i = 0; i < 7; i++) {
        s32 file = func_00184F48(0xA0, i + 4);
        s64 sectors = (*((s64 (**)(s32)) func_00251FD8Slot))(file);
        u8 *p;
        s32 flags;
        s16 w;
        s16 h;
        buffers[i] = func_00185278(128 * inline_fn(sectors));
        func_00184FC0(file, sectors, buffers[i]);
        while (func_00185008(file) != 3) {
        }
        (*((void (**)(s32)) func_00251F70Slot))(file);
        p = buffers[i];
        p += 0x18;
        flags = *((s32 *) p);
        p += 4;
        w = *((s16 *) p);
        p += 2;
        h = *((s16 *) p);
        p += 2;
        (*((void (**)(Tex17B688 *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(&tex[i], p, flags | 0x8000, w, h);
        (*((void (**)(Item17B688 *, Tex17B688 *, u32, u32)) njSetTextureNameSlot))(&D_0018A078[i], &tex[i], 0x89000000 + i, 0x40800000);
    }
    titleTexList.items = D_0018A078;
    titleTexList.count = 7;
    func_0017B390(&titleTexList);
    for (i = 0; i < 7; i++) {
        func_001852A0(buffers[i]);
    }
}
