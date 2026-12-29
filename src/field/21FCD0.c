#include "common.h"

extern void *FldBgGet(s32);
extern void FldBgDraw640x512(void *, void *);
extern void FldBgDraw1536x512(void *, void *);
extern void FldBgDraw640x1536(void *, void *);
extern void FldBgDraw1024x1024(void *, void *);
extern void FldBgDraw1024x512(void *, void *);
extern void FldBgDraw640x1024(void *, void *);
extern void GphWipeDrawStripB(void *, void *);
extern void GphWipeDrawStripA(void *, void *);
extern s32 gFldBgDrawOn;
extern s32 *gFldBgList;

typedef struct {
    u8 pad0[0x4];
    s8 unk4;
    u8 unk5;
} S21FCD0_temp_v0;

void FldBgDraw(void) {
    s32 temp_s1;
    s32 var_s0;
    s8 temp_v1_2;
    u8 temp_v1;
    S21FCD0_temp_v0 *temp_v0;
    temp_s1 = *gFldBgList;
    if (gFldBgDrawOn != 0) {
        var_s0 = 0;
        if (temp_s1 > 0) {
            do {
                temp_v0 = FldBgGet(var_s0);
                temp_v1 = temp_v0->unk5;
                if ((temp_v1 & 1) && (temp_v1 & 2)) {
                    temp_v1_2 = temp_v0->unk4;
                    switch (temp_v1_2) {
                        case 0:
                            FldBgDraw640x512(temp_v0, temp_v0);
                            break;
                        case 1:
                            FldBgDraw1536x512(temp_v0, temp_v0);
                            break;
                        case 2:
                            FldBgDraw640x1536(temp_v0, temp_v0);
                            break;
                        case 3:
                            FldBgDraw1024x1024(temp_v0, temp_v0);
                            break;
                        case 4:
                            FldBgDraw1024x512(temp_v0, temp_v0);
                            break;
                        case 5:
                            FldBgDraw640x1024(temp_v0, temp_v0);
                            break;
                        case 6:
                            GphWipeDrawStripB(temp_v0, temp_v0);
                            break;
                        case 7:
                            GphWipeDrawStripA(temp_v0, temp_v0);
                            break;
                    }
                }
                var_s0 += 1;
            }
            while (var_s0 < temp_s1);
        }
    }
}
