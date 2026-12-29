/* Textures: releasing all of them, and a view of them for debugging. */
#include "common.h"

typedef struct {
    s32 unk0[2];
    s32 value;
} I;

typedef struct {
    I *items;
    u32 count;
} L;

typedef struct {
    u32 id;
    u32 page;
    u8 unk8[0x10];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u32 width;
    u32 height;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x8];
    u16 unk40;
    u8 unk42[0x2];
} Texture;

typedef struct {
    u8 unk0[0x10];
    u32 pressed;
} Pad;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Vertex;

extern L *njCurrentTexList;
extern void gsMemFreeAll();
extern void thTexBufferInit();
extern void thTexMan_Init();
extern void thTexStateReset();
extern void thTexBufferFreeAll();
extern Texture *njTexMemList;
extern u32 njTexMemCount;
extern s32 thTexViewIndex;
extern s32 thTexViewEnabled;
extern s32 thTexViewBank;
extern s32 thTexViewLastIndex;
extern char D_003FE740[];
extern char D_003FE788[];
extern char D_003FE798[];
extern Pad *pdGetPeripheral();
extern s32 scePrintf();
extern void njDrawTexture(Vertex *, s32, s32, s32);

s32 thTexListGetNum(u32 n) {
    L *list = njCurrentTexList;

    /* one shared "return 0" in front of the body, as on the disc */
    if (list == 0) {
    none:
        return 0;
    }
    if (n >= list->count) {
        goto none;
    }
    return list->items[n].value;
}

void thTexReleaseAll(void) {
    gsMemFreeAll();
    thTexBufferFreeAll();
    thTexBufferInit();
    thTexMan_Init();
    thTexStateReset();
}

void thTexDebugView(void) {
    Vertex q[4];
    Pad *pad;
    f32 z;
    f32 right;
    f32 bottom;
    u32 page;
    pad = pdGetPeripheral(0);
    z = 30000.0f;
    if (pad->pressed & 0x100) {
        thTexViewEnabled = (thTexViewEnabled + 1) & 1;
    }
    if (!thTexViewEnabled) {
        return;
    }
    if ((pad->pressed & 0x4000) && thTexViewIndex > 0) {
        thTexViewLastIndex = thTexViewIndex;
        thTexViewIndex--;
        while (njTexMemList[thTexViewIndex].id == -1 && thTexViewIndex >= 0) {
            thTexViewIndex--;
        }
        if (thTexViewIndex < 0) {
            thTexViewIndex = thTexViewLastIndex;
        }
        scePrintf(D_003FE740, thTexViewIndex, njTexMemList[thTexViewIndex].unk34, njTexMemList[thTexViewIndex].width, njTexMemList[thTexViewIndex].height, njTexMemList[thTexViewIndex].unk2C, njTexMemList[thTexViewIndex].unk18, njTexMemList[thTexViewIndex].unk1C, njTexMemList[thTexViewIndex].id, njTexMemList[thTexViewIndex].unk40);
        if (njTexMemList[thTexViewIndex].page < 64) {
            thTexViewBank = njTexMemList[thTexViewIndex].page;
            scePrintf(D_003FE788, thTexViewBank);
        }
    }
    if ((pad->pressed & 0x8000) && thTexViewIndex < njTexMemCount) {
        thTexViewLastIndex = thTexViewIndex;
        thTexViewIndex++;
        while (njTexMemList[thTexViewIndex].id == -1 && thTexViewIndex < njTexMemCount) {
            thTexViewIndex++;
        }
        if (thTexViewIndex >= njTexMemCount) {
            thTexViewIndex = thTexViewLastIndex;
        }
        scePrintf(D_003FE798, thTexViewIndex, njTexMemList[thTexViewIndex].unk34, njTexMemList[thTexViewIndex].width, njTexMemList[thTexViewIndex].height, njTexMemList[thTexViewIndex].unk2C, njTexMemList[thTexViewIndex].unk18, njTexMemList[thTexViewIndex].unk1C, njTexMemList[thTexViewIndex].id, njTexMemList[thTexViewIndex].unk40);
        if (njTexMemList[thTexViewIndex].page < 64) {
            thTexViewBank = njTexMemList[thTexViewIndex].page;
            scePrintf(D_003FE788, thTexViewBank);
        }
    }
    if ((pad->pressed & 0x1000) && (thTexViewBank > 0)) {
        thTexViewBank--;
        scePrintf(D_003FE788, thTexViewBank);
    }
    if ((pad->pressed & 0x2000) && (thTexViewBank < 63)) {
        thTexViewBank++;
        scePrintf(D_003FE788, thTexViewBank);
    }
    if (njTexMemList[thTexViewIndex].id == (-1)) {
        return;
    }
    right = (f32) njTexMemList[thTexViewIndex].width;
    bottom = (f32) njTexMemList[thTexViewIndex].height;
    q[0].x = 64.0f;
    q[0].y = 64.0f;
    q[0].z = z;
    q[0].u = 0.0f;
    q[0].v = 0.0f;
    q[0].color = 0xFFFFFFFF;
    q[1].x = 64.0f;
    q[1].y = bottom + 64.0f;
    q[1].z = z;
    q[1].u = 0.0f;
    q[1].v = 1.0f;
    q[1].color = 0xFFFFFFFF;
    q[2].x = right + 64.0f;
    q[2].y = 64.0f;
    q[2].z = z;
    q[2].u = 1.0f;
    q[2].v = 0.0f;
    q[2].color = 0xFFFFFFFF;
    q[3].x = right + 64.0f;
    q[3].y = bottom + 64.0f;
    q[3].z = z;
    q[3].u = 1.0f;
    q[3].v = 1.0f;
    q[3].color = 0xFFFFFFFF;
    page = njTexMemList[thTexViewIndex].page;
    njTexMemList[thTexViewIndex].page = thTexViewBank;
    njDrawTexture(q, 4, njTexMemList[thTexViewIndex].id, 0);
    njTexMemList[thTexViewIndex].page = page;
}
