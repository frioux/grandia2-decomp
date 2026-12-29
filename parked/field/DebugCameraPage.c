/* PARKED at score 2565: same length; which saved registers hold two address halves and the two floats differs. */
#include "common.h"
#include "field_pad.h"

extern s32 gDebugPage;

inline static u64 DebugFlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}
typedef struct  {
    u16 flags;
    u16 unk2;
    f32 ax;
    f32 ay;
    f32 az;
    u8 unk10[0xC];
    s32 angz;
    s32 fov;
    f32 nearZ;
    f32 farZ;
    u8 unk2C[0x18];
    f32 bx;
    f32 by;
    f32 bz;
    f32 scale;
    s32 angx;
    s32 angy;
    f32 rate;
} DebugCamera;
typedef struct  {
    f32 unk0;
    f32 dist;
    f32 width;
    f32 height;
    f32 unk10;
    f32 unk14;
} DebugView;
typedef struct  {
    u8 bit : 1;
    u8 rest : 7;
} DebugBits;
extern s32 D_002364A0;
extern s32 D_002364A4;
extern s32 D_002364A8;
extern s32 D_002364AC;
extern char *gDebugOffOn[];
extern char *D_002364B0[];
extern char *D_002364C8[];
extern s8 gCamTiltEnabled;
extern DebugBits gCamLimitsEnabled;
extern DebugView gFieldDisplay;

DebugCamera *CamGet(void);
void CamLockSet(s32 a, s32 b);
void CamRoomInit(void);
void FieldCamSetZoomMode(s32 index);
f32 fabsf(f32 x);

void DebugCameraPage(void) {
    s32 changed = 0;
    DebugCamera *camera = CamGet();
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
                    CamLockSet(0, 0);
                    camera->flags &= ~7;
                } else {
                    CamLockSet(0, 1);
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
                if (gCamTiltEnabled) {
                    gCamTiltEnabled = 0;
                } else {
                    gCamTiltEnabled = 1;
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
                        f32 half = gFieldDisplay.width * 0.5f;
                        f32 dist = gFieldDisplay.dist;
                        half *= ((f32 (*)(s32)) (*((s32 *) 0x100A60)))(0x4000 - (fov >> 1));
                        camera->fov = fov;
                        gFieldDisplay.dist = half;
                        camera->scale = half * (scale / dist);
                        ((void (*)(s32)) (*((s32 *) 0x1009EC)))(fov);
                        ((void (*)(f32 *, s32)) (*((s32 *) 0x100960)))(&camera->ax, fov);
                    }
                }
                break;
            }
            case 8:
                D_002364A4 = 0x10;
                if (gFieldPad->held & 0x200) {
                f32 dist = gFieldDisplay.dist;
                s32 fov;
                if (gFieldPad->held & 0x40) {
                    dist -= dist * 0.03125f;
                }
                if (gFieldPad->held & 0x80) {
                    dist += dist * 0.03125f;
                }
                fov = ((s32) ((((f32 (*)(f32)) (*((s32 *) 0x101910)))((gFieldDisplay.width * 0.5f) / dist) * 65536.0) / 6.283184)) * 2;
                do {
                }
                while (0);
                camera->fov = fov;
                ((void (*)(s32)) (*((s32 *) 0x1009EC)))(fov);
                gFieldDisplay.dist = dist;
                ((void (*)(f32 *, s32)) (*((s32 *) 0x100960)))(&camera->ax, fov);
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
                FieldCamSetZoomMode(D_002364A8);
                CamRoomInit();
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
                gFieldDisplay.width -= 10.0f;
            }
                if (gFieldPad->held & 0x80) {
                gFieldDisplay.width += 10.0f;
            }
                break;
            case 14:
                D_002364A4 = 0x18;
                if (gFieldPad->held & 0x40) {
                gFieldDisplay.height -= 10.0f;
            }
                if (gFieldPad->held & 0x80) {
                gFieldDisplay.height += 10.0f;
            }
                break;
            case 15:
                D_002364A4 = 0x19;
                if (gFieldPad->held & 0x40) {
                gFieldDisplay.unk10 -= 10.0f;
            }
                if (gFieldPad->held & 0x80) {
                gFieldDisplay.unk10 += 10.0f;
            }
                break;
            case 16:
                D_002364A4 = 0x1A;
                if (gFieldPad->held & 0x40) {
                gFieldDisplay.unk14 -= 10.0f;
            }
                if (gFieldPad->held & 0x80) {
                gFieldDisplay.unk14 += 10.0f;
            }
                break;
            case 17:
                D_002364A4 = 0x1B;
                if (gFieldPad->pressed & 0xC0) {
                gCamLimitsEnabled.bit = ~gCamLimitsEnabled.bit;
            }
                break;
            default:
                D_002364A4 = 0;
                break;
        }
    }
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xA0002, STR_0023C160, 0);
    ((void (*)(s32, const char *)) (*((s32 *) 0x100818)))(D_002364A4 | 0x10000, STR_0023C168);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20005, STR_0023C170, camera->ax, camera->ay, camera->az);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20006, STR_0023C198, camera->bx, camera->by, camera->bz);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20007, STR_0023C1C0, (camera->angx * 360.0) / 65536.0, (camera->angy * 360.0) / 65536.0, (camera->angz * 360.0) / 65536.0);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20008, STR_0023C1E0, D_002364AC);
    switch (D_002364AC) {
        case 0:
        case 1:
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20009, STR_0023C1F0, (camera->angx * 360.0) / 65536.0);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000A, STR_0023C208, (camera->angy * 360.0) / 65536.0);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000B, STR_0023C220, (camera->angz * 360.0) / 65536.0);
            break;
        case 2:
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20009, STR_0023C238, camera->bx);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000A, STR_0023C208, camera->by);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000B, STR_0023C220, camera->bz);
            break;
        case 3:
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20009, STR_0023C250, camera->ax);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000A, STR_0023C208, camera->ay);
            ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000B, STR_0023C220, camera->az);
            break;
    }
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000C, STR_0023C268, D_002364C8[(camera->flags >> 1) & 1]);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000D, STR_0023C278, camera->rate);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000E, STR_0023C288, gDebugOffOn[gCamTiltEnabled]);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2000F, STR_0023C298, (camera->fov * 360.0) / 65536.0);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20010, STR_0023C2A8, gFieldDisplay.dist);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20011, STR_0023C2C0, camera->scale);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20012, STR_0023C2D8, D_002364B0[D_002364A8]);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20014, STR_0023C2E8, fabsf(camera->nearZ));
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20015, STR_0023C300, fabsf(camera->farZ));
    ((void (*)(s32, const char *)) (*((s32 *) 0x100818)))(0x20016, STR_0023C318);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20017, STR_0023C320, gFieldDisplay.width);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20018, STR_0023C338, gFieldDisplay.height);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x20019, STR_0023C350, gFieldDisplay.unk10, gFieldDisplay.unk14);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x2001B, STR_0023C370, gDebugOffOn[gCamLimitsEnabled.bit]);
}
