#include "common.h"

void func_00289A08(s32, s32, s32, s32, s32 *, s32 *, s32 *);
void func_00288C98(s32, s32);

typedef struct {
    u8 pad0[0x12C];
    s32 unk12C;
    u8 pad130[0x10];
} Slot;
typedef struct {
    Slot slots[2];
    s32 cur;
} SlotTable;
void func_0028A0B8(s32 src, s32 sfield, s32 dfield, s32 yoff, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 fieldFlag, s32 avg);
void func_0028B680(s32 *dmv, s32 *dmvector, s32 mvx, s32 mvy);
extern SlotTable D_003F91B8;
extern s32 D_003F8BC0;
extern s32 D_003F8BC4;
extern s32 D_003F8BCC;
extern s32 D_003F8BD8;
extern s32 D_003F8BD0;
extern s32 D_003F8BDC;
extern s32 D_003F8CDC;
extern s32 D_003F8D3C;
extern s32 D_003F8D6C;
extern char D_003FFF88[];
extern char D_003FFFA8[];
extern char D_003FFFC8[];
void func_00289A08(s32 bx, s32 by, s32 mbType, s32 motionType, s32 *pmv, s32 *mvfs, s32 *dmvector) {
    s32 dmv[2][2];
    s32 pred[2][2];
    s32 sel;
    s32 avg;
    s32 currentfield;
    s32 one;
    s32 two;

    one = 1;
    avg = 0;
    D_003F91B8.slots[D_003F91B8.cur].unk12C = 0;
    if ((mbType & 8) || D_003F8D3C == 2) {
        if (D_003F8D6C == 3) {
            if (motionType == 2 || !(mbType & 8)) {
                func_0028A0B8(D_003F8BC0, 0, 0, 0, 16, bx, by, pmv[0], pmv[1], 0, 0);
            } else if (motionType == one) {
                func_0028A0B8(D_003F8BC0, mvfs[0], 0, 0, 8, bx, by, pmv[0], pmv[1] >> 1, one, 0);
                func_0028A0B8(D_003F8BC0, mvfs[2], 1, 0, 8, bx, by, pmv[4], pmv[5] >> 1, one, 0);
            } else if (motionType == 3) {
                func_0028B680(&dmv[0][0], dmvector, pmv[0], pmv[1] >> 1);
                func_0028A0B8(D_003F8BC0, 0, 0, 0, 8, bx, by, pmv[0], pmv[1] >> 1, one, 0);
                func_0028A0B8(D_003F8BC0, 1, 0, 0, 8, bx, by, dmv[0][0], dmv[0][1], one, one);
                func_0028A0B8(D_003F8BC0, 1, 1, 0, 8, bx, by, pmv[0], pmv[1] >> 1, one, 0);
                func_0028A0B8(D_003F8BC0, 0, 1, 0, 8, bx, by, dmv[1][0], dmv[1][1], one, one);
            } else {
                func_00288C98(D_003FFF88, motionType);
            }
        } else {
            two = 2;
            currentfield = (D_003F8D6C == 2);
            sel = 0;
            pred[0][0] = D_003F8BCC;
            pred[0][1] = D_003F8BD8;
            pred[1][0] = D_003F8BD0;
            pred[1][1] = D_003F8BDC;
            if (D_003F8D3C == two && D_003F8CDC != 0) {
                sel = (currentfield != mvfs[0]);
            }
            if (motionType == 1 || !(mbType & 8)) {
                func_0028A0B8(pred[sel][mvfs[0]], 0, 0, 0, 16, bx, by, pmv[0], pmv[1], 0, 0);
            } else if (motionType == 2) {
                func_0028A0B8(pred[sel][mvfs[0]], 0, 0, 0, 8, bx, by, pmv[0], pmv[1], 0, 0);
                sel = 0;
                if (D_003F8D3C == 2 && D_003F8CDC != 0 && currentfield != mvfs[2]) {
                    sel = 1;
                }
                func_0028A0B8(pred[sel][mvfs[2]], 0, 0, 8, 8, bx, by, pmv[4], pmv[5], 0, 0);
            } else if (motionType == 3) {
                sel = 0;
                if (D_003F8CDC != 0) {
                    sel = 1;
                }
                func_0028B680(&dmv[0][0], dmvector, pmv[0], pmv[1]);
                func_0028A0B8(pred[0][currentfield], 0, 0, 0, 16, bx, by, pmv[0], pmv[1], 0, 0);
                func_0028A0B8(pred[sel][!currentfield], 0, 0, 0, 16, bx, by, dmv[0][0], dmv[0][1], 0, 1);
            } else {
                func_00288C98(D_003FFFA8, motionType);
            }
        }
        avg = 1;
    }
    if (mbType & 4) {
        if (D_003F8D6C == 3) {
            one = 1;
            if (motionType == 2) {
                func_0028A0B8(D_003F8BC4, 0, 0, 0, 16, bx, by, pmv[2], pmv[3], 0, avg);
            } else {
                func_0028A0B8(D_003F8BC4, mvfs[1], 0, 0, 8, bx, by, pmv[2], pmv[3] >> 1, one, avg);
                func_0028A0B8(D_003F8BC4, mvfs[3], 1, 0, 8, bx, by, pmv[6], pmv[7] >> 1, one, avg);
            }
        } else if (motionType == 1) {
            func_0028A0B8(mvfs[1] ? D_003F8BDC : D_003F8BD0, 0, 0, 0, 16, bx, by, pmv[2], pmv[3], 0, avg);
        } else if (motionType == 2) {
            func_0028A0B8(mvfs[1] ? D_003F8BDC : D_003F8BD0, 0, 0, 0, 8, bx, by, pmv[2], pmv[3], 0, avg);
            func_0028A0B8(mvfs[3] ? D_003F8BDC : D_003F8BD0, 0, 0, 8, 8, bx, by, pmv[6], pmv[7], 0, avg);
        } else {
            func_00288C98(D_003FFFC8, motionType);
        }
    }
}
