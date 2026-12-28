// Parked: score 50.
#include "common.h"
#include "slots.h"

typedef struct PlayerVtbl PlayerVtbl;

typedef struct {
    PlayerVtbl *vtbl;
} Player;

struct PlayerVtbl {
    u8 pad0[0x14];
    void (*destroy)(Player *);
    void (*open)(Player *, s32);
    void (*stop)(Player *);
    s32 (*getStatus)(Player *);
    void (*getTime)(Player *, s32 *, s32 *);
    void (*pause)(Player *, s32);
    void (*setVolume)(Player *, s32);
};

typedef struct {
    s32 type;
    s32 unk4;
    s32 width;
    s32 height;
    s32 unk10;
    void *buffer;
    s32 bufferSize;
    s32 unk1C;
    s32 unk20;
} PlayerParams;

extern Player *D_0010C4E4;
extern s32 D_0010C4E0;
extern PlayerParams D_0010D0D0;

void func_00108A38(s32 name, s32 arg1, u8 stereo, u8 mode) {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    (*(void (**)(char *, s32))scePrintfSlot)(STR_0010C840, name);
    (*(void (**)(void *, s32, s32))memsetSlot)(&D_0010D0D0, 0, 0x24);
    D_0010D0D0.unk20 = arg1;
    if (stereo == 0) {
        D_0010D0D0.type = 1;
    } else {
        D_0010D0D0.type = 2;
    }
    D_0010D0D0.unk1C = 1;
    D_0010D0D0.unk4 = 0x3E8000;
    switch (mode) {
    case 0:
        D_0010D0D0.width = 320;
        D_0010D0D0.height = 240;
        D_0010D0D0.unk10 = 3;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 1:
        D_0010D0D0.width = 640;
        D_0010D0D0.height = 480;
        D_0010D0D0.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 2:
        D_0010D0D0.width = 320;
        D_0010D0D0.height = 192;
        D_0010D0D0.unk10 = 3;
        x = 0.0f;
        y = 32.0f;
        width = 640.0f;
        height = 384.0f;
        break;
    case 3:
        D_0010D0D0.width = 320;
        D_0010D0D0.height = 192;
        D_0010D0D0.unk10 = 3;
        x = 0.0f;
        y = 48.0f;
        width = 640.0f;
        height = 352.0f;
        break;
    case 4:
        D_0010D0D0.width = 640;
        D_0010D0D0.height = 240;
        D_0010D0D0.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 5:
        D_0010D0D0.width = 320;
        D_0010D0D0.height = 480;
        D_0010D0D0.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 6:
        D_0010D0D0.width = 480;
        D_0010D0D0.height = 360;
        D_0010D0D0.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 480.0f;
        break;
    case 7:
    case 8:
        D_0010D0D0.width = 640;
        D_0010D0D0.height = 192;
        D_0010D0D0.unk10 = 5;
        x = 0.0f;
        y = 32.0f;
        width = 640.0f;
        height = 384.0f;
        break;
    case 9:
        D_0010D0D0.width = 640;
        D_0010D0D0.height = 176;
        D_0010D0D0.unk10 = 5;
        x = 0.0f;
        y = 48.0f;
        width = 640.0f;
        height = 352.0f;
        break;
    case 10:
        D_0010D0D0.width = 640;
        D_0010D0D0.height = 224;
        D_0010D0D0.unk10 = 5;
        y = 0.0f;
        x = y;
        width = 640.0f;
        height = 448.0f;
        break;
    }
    D_0010D0D0.bufferSize = (*(s32 (**)(PlayerParams *))func_002564F0_2Slot)(&D_0010D0D0);
    D_0010D0D0.buffer = (*(void *(**)(s32))memAllocSlot)(D_0010D0D0.bufferSize);
    if (D_0010D0D0.buffer == NULL) {
        func_0025EE20();
    }
    D_0010C4E4 = (*(Player *(**)(PlayerParams *))func_00256558_2Slot)(&D_0010D0D0);
    if (D_0010C4E4 == NULL) {
        func_0025EE20();
    }
    (*(void (**)(Player *, s32))func_00256A70_2Slot)(D_0010C4E4, 0);
    (*(void (**)(Player *, s32))func_00256A90Slot)(D_0010C4E4, 0xFF);
    (*(void (**)(Player *, s32))func_00256AB8Slot)(D_0010C4E4, 0);
    (*(void (**)(Player *, f32, f32))func_00256B00Slot)(D_0010C4E4, x, y);
    (*(void (**)(Player *, f32, f32))func_00256B08Slot)(D_0010C4E4, width, height);
    (*(void (**)(Player *, f32))func_00256B10Slot)(D_0010C4E4, 1.0f);
    D_0010C4E4->vtbl->pause(D_0010C4E4, D_0010C4E0);
    D_0010C4E4->vtbl->open(D_0010C4E4, name);
}
