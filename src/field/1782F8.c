#include "common.h"
#include "field_debug.h"

void func_001782F8(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 4);
    *arg2 = *(f32 *)((u8 *)(arg0) + 8);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0xC);
}

void func_00178318(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 3) = (u8) (*(u8 *)((u8 *)(arg0) + 3) | 1);
}

void func_00178328(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 3) = (u8) (*(u8 *)((u8 *)(arg0) + 3) & 0xFE);
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u8 pad0[8];
    Vec3 pos;
} Model;

typedef struct {
    u8 pad0[0x24];
    Model *model;
} Member;

typedef struct {
    u8 pad0[3];
    u8 flags;
    Vec3 pos;
    u8 pad10[0x2C];
    f32 scale;
} Light;

extern s32 D_00236418;
extern s32 D_0023641C;
extern char D_00236420[];
extern Vec3 D_00236440[];
extern char D_002457B8[];
extern f32 D_00245780;
extern f32 D_00245784;
extern f32 D_00245788;
extern f32 D_0024578C;
extern f32 D_00245790;
extern f32 D_00245794;
extern f32 D_00245798;
extern f32 D_0024579C;
extern f32 D_002457A0;
extern f32 D_002457A4;
extern f32 D_002457A8;
extern f32 D_002457AC;
extern f32 D_002457B0;

Member *func_001CEE38(s32 index);
Light *FldPointLightGet(s32 type);
void func_001781D8(Light *light, f32 x, f32 y, f32 z);

#define njSin (*(f32 (**)(f32))0x101978)
#define njCos (*(f32 (**)(f32))0x10192C)
#define njSetBlendMode (*(void (**)(s32, s32))0x100588)

void DebugLightTestPage(void) {
    Vec3 pos;
    Model *model;
    Light *light;
    f32 x;
    f32 y;
    f32 z;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_0023641C--;
        }
        if (gFieldPad->pressed & 0x20) {
            D_0023641C++;
        }
        if (D_0023641C >= 16) {
            D_0023641C = 0;
        }
        if (D_0023641C < 0) {
            D_0023641C = 15;
        }
    }
    if (D_00236418 == 0) {
        (*(void (**)(char *))0x100300)(STR_0023BD60);
        (*(void (**)(char *, char *, s32, s32))0x100A20)(D_002457B8, STR_0023BD68, 0, 0);
        (*(void (**)(char *))0x10077C)(D_00236420);
        D_00236418 = 1;
        D_00245780 = 0.0f;
        D_00245784 = 200.0f;
        D_00245788 = 0.0f;
        D_0024578C = 20.0f;
        D_00245790 = 20.0f;
        D_00245794 = 30.0f;
        D_00245798 = 1.0f;
        D_0024579C = 0.1f;
        D_002457A0 = 3.0f;
        D_002457A4 = 2.0f;
        D_002457A8 = 0.0f;
        D_002457AC = 0.0f;
    }
    if (gFieldPad->held & 0x200) {
        switch (D_0023641C) {
        case 0:
            if (gFieldPad->held & 0x40) {
                D_00245780 -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_00245780 += 10.0f;
            }
            break;
        case 1:
            if (gFieldPad->held & 0x40) {
                D_00245784 -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_00245784 += 10.0f;
            }
            break;
        case 2:
            if (gFieldPad->held & 0x40) {
                D_00245788 -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_00245788 += 10.0f;
            }
            break;
        case 3:
            if (gFieldPad->held & 0x40) {
                D_0024578C -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024578C += 10.0f;
            }
            break;
        case 4:
            if (gFieldPad->held & 0x40) {
                D_00245790 -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_00245790 += 10.0f;
            }
            break;
        case 5:
            if (gFieldPad->held & 0x40) {
                D_00245794 -= 1.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_00245794 += 1.0f;
            }
            break;
        case 6:
            if (gFieldPad->pressed & 0x40) {
                D_002457A0 -= 1.0f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002457A0 += 1.0f;
            }
            break;
        case 7:
            if (gFieldPad->held & 0x40) {
                D_002457A4 -= 1.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_002457A4 += 1.0f;
            }
            break;
        case 8:
            if (gFieldPad->pressed & 0x40) {
                D_00245798 -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00245798 += 0.1f;
            }
            break;
        case 9:
            if (gFieldPad->pressed & 0x40) {
                D_002457A8 -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002457A8 += 0.1f;
            }
            break;
        case 10:
            if (gFieldPad->pressed & 0x40) {
                D_0024579C -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_0024579C += 0.1f;
            }
            break;
        case 11:
            if (gFieldPad->pressed & 0x40) {
                D_002457AC -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002457AC += 0.1f;
            }
            break;
        }
    }
    D_002457B0 = D_002457B0 + 0.026179166666666667;
    if (D_002457B0 > 6.283) {
        D_002457B0 = 0.0f;
    }
    model = func_001CEE38(0)->model;
    pos.x = model->pos.x + D_00245780 + D_0024578C * njCos(D_002457B0 * D_002457A0);
    pos.z = model->pos.z + D_00245788 + D_00245790 * njSin(D_002457B0 * D_002457A0);
    pos.y = model->pos.y + D_00245784 + D_00245794 * njSin(D_002457B0 * D_002457A4);
    light = FldPointLightGet(3);
    light->flags |= 1;
    light->scale = njSin(D_00245798 * D_002457A8) + 1.0f;
    light->pos.x = pos.x;
    light->pos.y = pos.y;
    light->pos.z = pos.z;
    x = D_0024579C * njSin(D_002457B0 * D_002457AC) + 1.0f;
    y = D_0024579C * njCos(D_002457B0 * D_002457AC) + 1.0f;
    z = njSin(D_002457B0 * D_002457AC);
    func_001781D8(light, x, y, D_0024579C * (z - njCos(D_002457B0 * D_002457AC)) + 1.0f);
    (*(void (**)(char *))0x100A14)(D_00236420);
    (*(s32 (**)(s32))0x100A24)(0);
    D_00236440[0].x = pos.x;
    D_00236440[0].y = pos.y;
    D_00236440[0].z = pos.z;
    njSetBlendMode(0, 8);
    njSetBlendMode(1, 10);
    (*(void (**)(Vec3 *, s32, s32))0x100618)(D_00236440, 0, 0x30);
    njSetBlendMode(0, 8);
    njSetBlendMode(1, 1);
    if (!(gFieldPad->held & 0x400)) {
        DebugPuts((D_0023641C + 5) | 0x10000, STR_0023BD78);
        DebugPrintf(0x20005, STR_0023BD80, D_00245780);
        DebugPrintf(0x20006, STR_0023BD90, D_00245784);
        DebugPrintf(0x20007, STR_0023BDA0, D_00245788);
        DebugPrintf(0x20008, STR_0023BDB0, D_0024578C);
        DebugPrintf(0x20009, STR_0023BDC0, D_00245790);
        DebugPrintf(0x2000A, STR_0023BDD0, D_00245794);
        DebugPrintf(0x2000C, STR_0023BDE0, D_002457A4);
        DebugPrintf(0x2000B, STR_0023BDF0, D_002457A0);
        DebugPrintf(0x2000D, STR_0023BE00, D_00245798);
        DebugPrintf(0x2000E, STR_0023BDE0, D_002457A8);
        DebugPrintf(0x2000F, STR_0023BE10, D_0024579C);
        DebugPrintf(0x20010, STR_0023BDE0, D_002457AC);
    }
}
