#include "common.h"
#include "field_msg.h"
#include "field_debug.h"

f32 func_00214870(f32 x);

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisE(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = func_00214870(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    (*(f32 (**)(f32))0x101994)(lengthSq);
    angle = (*(f32 (**)(f32))0x101904)(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

extern u8 gFieldMenuOpen;
extern u16 D_00236E0C; /* frames until the noted message is closed */
extern u16 D_00236E0E; /* that message's id */

s32 func_002220D8(void);
void func_00222518(f32 *a, f32 *b);
void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s8 unk6;
    s8 unk7;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    u8 unkB;
    u8 padC[8];
    f32 x, y, z;
} Hta;

extern s32 D_00236B08;
extern s32 D_00236B0C;
extern s32 D_00236B10;
extern char *D_00236B00[];
extern s8 D_00239809;
extern Hta *D_00245A18;
extern s32 func_001E0B20(void);
extern void func_001E0B30(s32);
extern Hta *func_001E1B18(s32);
extern void func_001E1C48(Hta *);

void DebugHtaPage(void) {
    s32 i;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236B08 -= 1;
            if (D_00236B08 < 0) {
                D_00236B08 = 2;
            }
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236B08 += 1;
            if (D_00236B08 >= 3) {
                D_00236B08 = 0;
            }
        }
        switch (D_00236B08) {
        case 0:
            D_00236B0C = 0;
            if (gFieldPad->pressed & 0xC0) {
                if (D_00239809 == 1) {
                    D_00239809 = 0;
                } else {
                    D_00239809 = 1;
                }
            }
            break;
        case 1:
            D_00236B0C = D_00236B08;
            if (gFieldPad->pressed & 0xC0) {
                if (func_001E0B20() != 0) {
                    func_001E0B30(0);
                } else {
                    func_001E0B30(1);
                }
            }
            break;
        case 2:
            D_00236B0C = D_00236B08;
            if (gFieldPad->pressed & 0x40) {
                D_00236B10 -= 1;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236B10 += 1;
            }
            if (D_00236B10 < 0) {
                D_00236B10 = 0;
            }
            break;
        }
    }
    DebugPuts((D_00236B0C + 5) | 0x10000, STR_0023D958);
    DebugPrintf(0x20005, STR_0023D960, D_00236B00[D_00239809]);
    DebugPrintf(0x20006, STR_0023D970, D_00236B00[func_001E0B20()]);
    DebugPrintf(0x20007, STR_0023D980, D_00236B10);
    for (i = 0; i < 3; i++) {
        D_00245A18 = func_001E1B18(D_00236B10 + i);
        if (D_00245A18 != 0) {
            s32 column = (i * 13 + 2) << 16;
            f32 x, y, z;

            DebugPrintf(column | 9, STR_0023D988, D_00245A18->unk2);
            DebugPrintf(column | 0xA, STR_0023D998, D_00245A18->unk4);
            DebugPrintf(column | 0xB, STR_0023D9A8, D_00245A18->unk5);
            DebugPrintf(column | 0xC, STR_0023D9B8, D_00245A18->unk6);
            DebugPrintf(column | 0xD, STR_0023D9C8, D_00245A18->unk7);
            DebugPrintf(column | 0xE, STR_0023D9D8, D_00245A18->unk8);
            DebugPrintf(column | 0xF, STR_0023D9E8, D_00245A18->unk9);
            DebugPrintf(column | 0x10, STR_0023D9F8, D_00245A18->unkA);
            DebugPrintf(column | 0x11, STR_0023DA08, D_00245A18->unkB);
            DebugPuts(column | 0x12, STR_0023DA18);
            x = D_00245A18->x;
            y = D_00245A18->y;
            z = D_00245A18->z;
            DebugPrintf(column | 0x13, STR_0023DA20, x);
            DebugPrintf(column | 0x14, STR_0023DA30, y);
            DebugPrintf(column | 0x15, STR_0023DA40, z);
            if (i == 0) {
                func_001E1C48(D_00245A18);
            }
        }
    }
}
