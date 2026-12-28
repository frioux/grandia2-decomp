/* PARKED at score 2670: same length; which saved registers hold two address halves and the two floats differs. */
#include "common.h"
#include "field_debug.h"

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ f32 ax;
    /* 0x08 */ f32 ay;
    /* 0x0C */ f32 az;
    /* 0x10 */ u8 unk10[0xC];
    /* 0x1C */ s32 angz;
    /* 0x20 */ s32 fov;
    /* 0x24 */ f32 nearZ;
    /* 0x28 */ f32 farZ;
    /* 0x2C */ u8 unk2C[0x18];
    /* 0x44 */ f32 bx;
    /* 0x48 */ f32 by;
    /* 0x4C */ f32 bz;
    /* 0x50 */ f32 scale;
    /* 0x54 */ s32 angx;
    /* 0x58 */ s32 angy;
    /* 0x5C */ f32 rate;
} DebugCamera;

typedef struct {
    f32 unk0;
    f32 dist;
    f32 width;
    f32 height;
    f32 unk10;
    f32 unk14;
} DebugView;

typedef struct {
    u8 bit : 1;
    u8 rest : 7;
} DebugBits;

extern s32 D_002364A0;
extern s32 D_002364A4;
extern s32 D_002364A8;
extern s32 D_002364AC;
extern char *D_00236490[];
extern char *D_002364B0[];
extern char *D_002364C8[];
extern s8 D_002397FE;
extern DebugBits D_0023980D;
extern DebugView D_00239E28;

DebugCamera *func_00212DB8(void);
void func_00212DC8(s32 a, s32 b);
void func_00212908(void);
void func_001FCDF8(s32 index);
f32 fabsf(f32 x);

#define SetFov (*(void (**)(s32))0x1009EC)
#define SetCamera (*(void (**)(f32 *, s32))0x100960)
#define Cot (*(f32 (**)(s32))0x100A60)
#define Atan (*(f32 (**)(f32))0x101910)
#define ANGLE(a) ((a) * 360.0 / 65536.0)

void DebugCameraPage(void) {
    s32 changed = 0;
    DebugCamera *camera = func_00212DB8();

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_002364A0--;
        }
        if (gFieldPad->pressed & 0x20) {
            D_002364A0++;
        }
        if (D_002364A0 >= 0x12) {
            D_002364A0 = 0;
        }
        if (D_002364A0 < 0) {
            D_002364A0 = 0x11;
        }
        switch (D_002364A0) {
        case 0:
            D_002364A4 = 0x8;
            if (gFieldPad->pressed & 0x40) {
                D_002364AC--;
                changed = 1;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002364AC++;
                changed = 1;
            }
            if (D_002364AC < 0) {
                D_002364AC = 0;
                changed = 1;
            }
            if (D_002364AC >= 4) {
                D_002364AC = 3;
                changed = 1;
            }
            if (changed) {
                if (D_002364AC == 0) {
                    func_00212DC8(0, 0);
                    camera->flags &= ~7;
                } else {
                    func_00212DC8(0, 1);
                }
                if (D_002364AC == 1) {
                    camera->flags &= ~6;
                }
                if (D_002364AC == 2) {
                    camera->flags |= 2;
                    camera->flags &= ~4;
                }
                if (D_002364AC == 3) {
                    camera->flags |= 2;
                    camera->flags &= ~4;
                }
            }
            break;
        case 1:
            D_002364A4 = 0x9;
            switch (D_002364AC) {
            case 1:
                if (gFieldPad->held & 0x40) {
                    camera->angx -= 0x30;
                }
                if (gFieldPad->held & 0x80) {
                    camera->angx += 0x30;
                }
                break;
            case 2:
                if (gFieldPad->pressed & 0x40) {
                    camera->bx -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->bx += 10.0f;
                }
                break;
            case 3:
                if (gFieldPad->pressed & 0x40) {
                    camera->ax -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->ax += 10.0f;
                }
                break;
            }
            break;
        case 2:
            D_002364A4 = 0xA;
            switch (D_002364AC) {
            case 1:
                if (gFieldPad->held & 0x40) {
                    camera->angy -= 0x30;
                }
                if (gFieldPad->held & 0x80) {
                    camera->angy += 0x30;
                }
                break;
            case 2:
                if (gFieldPad->pressed & 0x40) {
                    camera->by -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->by += 10.0f;
                }
                break;
            case 3:
                if (gFieldPad->pressed & 0x40) {
                    camera->ay -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->ay += 10.0f;
                }
                break;
            }
            break;
        case 3:
            D_002364A4 = 0xB;
            switch (D_002364AC) {
            case 1:
                if (gFieldPad->held & 0x40) {
                    camera->angz -= 0x30;
                }
                if (gFieldPad->held & 0x80) {
                    camera->angz += 0x30;
                }
                break;
            case 2:
                if (gFieldPad->pressed & 0x40) {
                    camera->bz -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->bz += 10.0f;
                }
                break;
            case 3:
                if (gFieldPad->pressed & 0x40) {
                    camera->az -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->az += 10.0f;
                }
                break;
            }
            if (D_002364AC == 0) {
                camera->flags &= ~7;
            }
            if (D_002364AC == 1) {
                camera->flags |= 1;
                camera->flags &= ~6;
            }
            if (D_002364AC == 2) {
                camera->flags |= 3;
                camera->flags &= ~4;
            }
            if (D_002364AC == 3) {
                camera->flags |= 3;
                camera->flags &= ~4;
            }
            break;
        case 4:
            D_002364A4 = 0xC;
            if (gFieldPad->pressed & 0xC0) {
                if (camera->flags & 2) {
                    camera->flags &= ~2;
                } else {
                    camera->flags |= 2;
                }
            }
            break;
        case 5:
            D_002364A4 = 0xD;
            if (gFieldPad->held & 0x40) {
                camera->rate -= 0.01f;
            }
            if (gFieldPad->held & 0x80) {
                camera->rate += 0.01f;
            }
            break;
        case 6:
            D_002364A4 = 0xE;
            if (gFieldPad->pressed & 0xC0) {
                if (D_002397FE) {
                    D_002397FE = 0;
                } else {
                    D_002397FE = 1;
                }
            }
            break;
        case 7: {
            s32 fov;
            f32 scale;
            s32 moved;

            D_002364A4 = 0xF;
            moved = 0;
            fov = camera->fov;
            scale = camera->scale;
            if (gFieldPad->held & 0x200) {
                if (gFieldPad->held & 0x40) {
                    fov -= 0x5B;
                    moved = 1;
                }
                if (gFieldPad->held & 0x80) {
                    fov += 0x5B;
                    moved = 1;
                }
                if (fov < 0x38E) {
                    fov = 0x38E;
                }
                if (fov > 0x638E) {
                    fov = 0x638E;
                }
                if (moved) {
                    f32 half = D_00239E28.width * 0.5f;
                    f32 dist = D_00239E28.dist;

                    half *= Cot(0x4000 - (fov >> 1));
                    camera->fov = fov;
                    D_00239E28.dist = half;
                    camera->scale = scale / dist * half;
                    SetFov(fov);
                    SetCamera(&camera->ax, fov);
                }
            }
            break;
        }
        case 8:
            D_002364A4 = 0x10;
            if (gFieldPad->held & 0x200) {
                f32 dist = D_00239E28.dist;
                s32 fov;

                if (gFieldPad->held & 0x40) {
                    dist -= dist * 0.03125f;
                }
                if (gFieldPad->held & 0x80) {
                    dist += dist * 0.03125f;
                }
                fov = (s32)(Atan(D_00239E28.width * 0.5f / dist) * 65536.0 / 6.283184) * 2;
                do {
                } while (0);
                camera->fov = fov;
                SetFov(fov);
                D_00239E28.dist = dist;
                SetCamera(&camera->ax, fov);
            }
            break;
        case 9:
            D_002364A4 = 0x11;
            if (gFieldPad->held & 0x40) {
                camera->scale -= camera->scale * 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                camera->scale += camera->scale * 0.02f;
            }
            break;
        case 10:
            D_002364A4 = 0x12;
            if (gFieldPad->pressed & 0x40) {
                D_002364A8--;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002364A8++;
            }
            if (D_002364A8 < 0) {
                D_002364A8 = 0;
            }
            if (D_002364A8 >= 5) {
                D_002364A8 = 4;
            }
            if (gFieldPad->held & 2) {
                func_001FCDF8(D_002364A8);
                func_00212908();
            }
            break;
        case 11:
            D_002364A4 = 0x14;
            if (gFieldPad->held & 0x40) {
                camera->nearZ -= camera->nearZ * 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                camera->nearZ += camera->nearZ * 0.02f;
            }
            break;
        case 12:
            D_002364A4 = 0x15;
            if (gFieldPad->held & 0x40) {
                camera->farZ -= camera->farZ * 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                camera->farZ += camera->farZ * 0.02f;
            }
            break;
        case 13:
            D_002364A4 = 0x17;
            if (gFieldPad->held & 0x40) {
                D_00239E28.width -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_00239E28.width += 10.0f;
            }
            break;
        case 14:
            D_002364A4 = 0x18;
            if (gFieldPad->held & 0x40) {
                D_00239E28.height -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_00239E28.height += 10.0f;
            }
            break;
        case 15:
            D_002364A4 = 0x19;
            if (gFieldPad->held & 0x40) {
                D_00239E28.unk10 -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_00239E28.unk10 += 10.0f;
            }
            break;
        case 16:
            D_002364A4 = 0x1A;
            if (gFieldPad->held & 0x40) {
                D_00239E28.unk14 -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_00239E28.unk14 += 10.0f;
            }
            break;
        case 17:
            D_002364A4 = 0x1B;
            if (gFieldPad->pressed & 0xC0) {
                D_0023980D.bit = ~D_0023980D.bit;
            }
            break;
        default:
            D_002364A4 = 0;
            break;
        }
    }
    DebugPrintf(0xA0002, STR_0023C160, 0);
    DebugPuts(D_002364A4 | 0x10000, STR_0023C168);
    DebugPrintf(0x20005, STR_0023C170, camera->ax, camera->ay, camera->az);
    DebugPrintf(0x20006, STR_0023C198, camera->bx, camera->by, camera->bz);
    DebugPrintf(0x20007, STR_0023C1C0, ANGLE(camera->angx), ANGLE(camera->angy), ANGLE(camera->angz));
    DebugPrintf(0x20008, STR_0023C1E0, D_002364AC);
    switch (D_002364AC) {
    case 0:
    case 1:
        DebugPrintf(0x20009, STR_0023C1F0, ANGLE(camera->angx));
        DebugPrintf(0x2000A, STR_0023C208, ANGLE(camera->angy));
        DebugPrintf(0x2000B, STR_0023C220, ANGLE(camera->angz));
        break;
    case 2:
        DebugPrintf(0x20009, STR_0023C238, camera->bx);
        DebugPrintf(0x2000A, STR_0023C208, camera->by);
        DebugPrintf(0x2000B, STR_0023C220, camera->bz);
        break;
    case 3:
        DebugPrintf(0x20009, STR_0023C250, camera->ax);
        DebugPrintf(0x2000A, STR_0023C208, camera->ay);
        DebugPrintf(0x2000B, STR_0023C220, camera->az);
        break;
    }
    DebugPrintf(0x2000C, STR_0023C268, D_002364C8[(camera->flags >> 1) & 1]);
    DebugPrintf(0x2000D, STR_0023C278, camera->rate);
    DebugPrintf(0x2000E, STR_0023C288, D_00236490[D_002397FE]);
    DebugPrintf(0x2000F, STR_0023C298, ANGLE(camera->fov));
    DebugPrintf(0x20010, STR_0023C2A8, D_00239E28.dist);
    DebugPrintf(0x20011, STR_0023C2C0, camera->scale);
    DebugPrintf(0x20012, STR_0023C2D8, D_002364B0[D_002364A8]);
    DebugPrintf(0x20014, STR_0023C2E8, fabsf(camera->nearZ));
    DebugPrintf(0x20015, STR_0023C300, fabsf(camera->farZ));
    DebugPuts(0x20016, STR_0023C318);
    DebugPrintf(0x20017, STR_0023C320, D_00239E28.width);
    DebugPrintf(0x20018, STR_0023C338, D_00239E28.height);
    DebugPrintf(0x20019, STR_0023C350, D_00239E28.unk10, D_00239E28.unk14);
    DebugPrintf(0x2001B, STR_0023C370, D_00236490[D_0023980D.bit]);
}
