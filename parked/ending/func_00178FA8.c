// Parked: score 755. The wait loop of the first read keeps the handle in another register.
#pragma oldas
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0xC];
} Item178FA8;
typedef struct  {
    u8 unk0[0x2C];
} Tex178FA8;
typedef struct  {
    Item178FA8 *items;
    s32 count;
} List178FA8;
extern u8 *D_0017FA60;
extern s32 D_0017FA64;
extern s32 D_0017FA68;
extern List178FA8 D_0017FC38;
extern Item178FA8 D_001826D8[];
extern u8 *D_00182864;
extern u8 *D_0018287C;
extern u8 *D_00182880;
extern u8 *D_00182884;
extern s32 D_00182888;
extern char D_00182F00[];
extern s32 func_00178F28();
extern s32 func_00179638();
extern s32 func_0017B230(s32, s32);
extern s32 func_0017B278(s32, s32, u8 *);
extern s32 func_0017B2C0();
extern u8 *func_0017D180(s32);
extern void func_0017D1A8();
extern void func_0017D8C8();

void func_00178FA8(void) {
    u8 unused[0x20];
    u8 *buf[2];
    Tex178FA8 tex[2];
    long i;
    D_0017FA60 = func_0017D180(0xD4);
    D_0017FA68 = 0;
    D_0017FA64 = 0xA0;
    gdFsChangeDir(D_00182F00);
    gdFsChangeDir(STR_00182FA8);
    func_00178F28(STR_00182FB0, 5);
    for (i = 0; i < 1; i++) {
        s32 file;
        s64 sectors;
        u8 *p;
        s16 w;
        s32 flags;
        s16 h;
        file = func_0017B230(0xA0, i + 4);
        sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        buf[i] = func_0017D180(sectors * 2048);
        func_0017B278(file, sectors, buf[i]);
        while (func_0017B2C0(flags = file) != 3) {
        }
        (*((void (**)(s32)) afsCloseSlot))(flags);
        p = buf[i];
        p += 0x18;
        flags = *((s32 *) p);
        p += 4;
        w = *((s16 *) p);
        p += 2;
        h = *((s16 *) p);
        p += 2;
        (*((void (**)(Tex178FA8 *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(&tex[i], p, flags | 0x8000, w, h);
        (*((void (**)(Item178FA8 *, Tex178FA8 *, s32, u32)) njSetTextureNameSlot))(&D_001826D8[i], &tex[i], 0x88000000 + i, 0x40800000);
    }
    D_0017FC38.items = D_001826D8;
    D_0017FC38.count = i;
    func_00179638(&D_0017FC38);
    (*((void (**)(List178FA8 *)) njSetTextureSlot))(&D_0017FC38);
    (*((void (**)(s32)) njSetTextureNumSlot))(0);
    for (i = 0; i < 1; i++) {
        func_0017D1A8(buf[i]);
    }
    for (i = 0; i < 4; i++) {
        s32 file;
        s64 sectors;
        file = func_0017B230(0xA0, (s32) i);
        sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        switch (i) {
            case 0:
                D_0018287C = func_0017D180(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(D_0018287C, 0, sectors * 2048);
                func_0017B278(file, sectors, D_0018287C);
                break;
            case 1:
                D_00182880 = func_0017D180(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(D_00182880, 0, sectors * 2048);
                func_0017B278(file, sectors, D_00182880);
                D_00182888 = sectors * 2048;
                break;
            case 2:
                D_00182864 = func_0017D180(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(D_00182864, 0, sectors * 2048);
                func_0017B278(file, sectors, D_00182864);
                func_0017D8C8(D_00182864);
                break;
            case 3:
                D_00182884 = func_0017D180(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(D_00182884, 0, sectors * 2048);
                func_0017B278(file, sectors, D_00182884);
                break;
        }
        while (func_0017B2C0(file) != 3) {
        }
        (*((void (**)(s32)) afsCloseSlot))(file);
    }
}
