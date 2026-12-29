#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0xC];
} Item179748;
typedef struct  {
    u8 unk0[0x2C];
} Tex179748;
typedef struct  {
    Item179748 *items;
    s32 count;
} List179748;
extern s16 *D_00187AB8;
extern s32 D_00187ABC;
extern s32 D_00187AC0;
extern List179748 D_00187C60;
extern Item179748 D_0018B618[];
extern u8 *D_0018BA98;
extern u8 *D_0018BA9C;
extern u8 *D_0018BAA0;
extern s32 D_0018BAA4;
extern char D_0018CB88[];
extern char D_0018CB90[];
extern s32 func_001796C8();
extern s32 func_0017B390();
extern s32 func_00184F48(s32, s32);
extern s32 func_00184FC0(s32, s32, void *);
extern s32 func_00185008();
extern s32 func_00185190();
extern u8 *func_00185278(s32);
extern void func_001852A0();

void func_00179748(void) {
    u8 unused[0x20];
    u8 *buf[2];
    Tex179748 tex[2];
    long i;
    s32 file;
    s64 sectors;
    njWaitVSync();
    D_00187AB8 = func_00185278(0xD4);
    (*((void (**)(u8 *, s32, s32)) memsetSlot))(D_00187AB8, 0, 0xD4);
    D_00187ABC = 0xA0;
    D_00187AC0 = 0;
    func_00185190(D_0018CB88);
    func_00185190(D_0018CB90);
    func_001796C8(STR_0018CB98, 0xF);
    for (i = 0; i < 2; i++) {
        u8 *p;
        s32 flags;
        s16 w;
        s16 h;

        file = func_00184F48(0xA0, i + 0xC);
        sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        buf[i] = func_00185278(sectors * 2048);
        (*((void (**)(u8 *, s32, s32)) memsetSlot))(buf[i], 0, sectors * 2048);
        func_00184FC0(file, (s32) sectors, buf[i]);
        do {
            njWaitVSync();
        }
        while (func_00185008(file) != 3);
        (*((void (**)(s32)) afsCloseSlot))(file);
        p = buf[i];
        p += 0x18;
        flags = *((s32 *) p);
        p += 4;
        w = *((s16 *) p);
        p += 2;
        h = *((s16 *) p);
        p += 2;
        (*((void (**)(Tex179748 *, u8 *, s32, s32, s32)) njSetTextureInfoSlot))(&tex[i], p, (i) ? (flags) : (flags | 0x8000), w, h);
        (*((void (**)(Item179748 *, Tex179748 *, s32, u32)) njSetTextureNameSlot))(&D_0018B618[i], &tex[i], 0x89000010 + i, 0x40800000);
    }
    D_00187C60.items = D_0018B618;
    D_00187C60.count = i;
    func_0017B390(&D_00187C60);
    (*((s32 (**)(List179748 *)) njSetTextureSlot))(&D_00187C60);
    njSetTextureNum(0);
    for (i = 0; i < 2; i++) {
        func_001852A0(buf[i]);
    }
    for (i = 0; i < 3; i++) {
        if (i == 2) {
            file = func_00184F48(0xA0, 0xE);
        } else {
            file = func_00184F48(0xA0, i);
        }
        sectors = (*((s64 (**)(s32)) afsGetSectorsSlot))(file);
        switch (i) {
            case 0:
                D_0018BA98 = func_00185278(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(D_0018BA98, 0, sectors * 2048);
                func_00184FC0(file, (s32) sectors, D_0018BA98);
                break;
            case 1:
                D_0018BA9C = func_00185278(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(D_0018BA9C, 0, sectors * 2048);
                func_00184FC0(file, (s32) sectors, D_0018BA9C);
                D_0018BAA4 = sectors * 2048;
                break;
            case 2:
                D_0018BAA0 = func_00185278(sectors * 2048);
                (*((void (**)(u8 *, s32, s32)) memsetSlot))(D_0018BAA0, 0, sectors * 2048);
                func_00184FC0(file, (s32) sectors, D_0018BAA0);
                break;
        }
        do {
            njWaitVSync();
        }
        while (func_00185008(file) != 3);
        (*((void (**)(s32)) afsCloseSlot))(file);
    }
}
