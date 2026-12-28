#include "common.h"

typedef struct SceMpegPredArg {
    u8 data[0x1C];
} SceMpegPredArg;

typedef struct SceMpegMbSlot {
    u8 *predBuf;
    u32 blockBuf;
    s32 predSrcA[4];
    s32 predSrcB[4];
    void (*predFuncA[4])(void *);
    void (*predFuncB[4])(void *);
    SceMpegPredArg predArgA[4];
    SceMpegPredArg predArgB[4];
    u8 *dst;
    s32 predCount;
    s32 intra;
    s32 dctType;
    s32 predPending;
    s32 skipped;
} SceMpegMbSlot;
typedef struct SceMpegMbSlots {
    SceMpegMbSlot slot[2];
    s32 cur;
    s32 unk284;
} SceMpegMbSlots;
extern SceMpegMbSlots D_003F91B8;
extern s32 D_003F8CC8;
s32 func_0028B808(void);
s32 func_002896D0(s32, s32, s32, s32, s32 *, s32 *, s32 *);
s32 func_0028B460(void);
void func_00288CC8(s32);
void func_0028A4D8(s32);
u32 func_0028C9E8(s32);
s32 func_0028BB68(s32, s32);
s32 func_0028BA40(s32, s32 *, s32 *, s32 *);
s32 func_0028BD68(void *, s32 *, void *, s32 *);
s32 func_0028BE38(s32 *, s32 *, s32 *, void *, void *, void *);
extern char D_004000C0[];
s32 func_0028BB68(s32 unused, s32 n) {
    u8 buf[0x20];
    u8 b20[0x10];
    u8 b30[0x10];
    s32 i;
    s32 cnt;
    s32 a;
    s32 b;
    s32 c;
    s32 ret;

    i = 0;
    cnt = 0;
    ret = func_0028BA40(n, &i, &cnt, buf);
    if (ret != 0) {
        return ret;
    }
    D_003F8CC8 = 0;
    for (;;) {
        if (i >= n) {
            return 0;
        }
        D_003F91B8.slot[D_003F91B8.cur].skipped = 0;
        if (func_0028B460() == 0) {
            return 2;
        }
        if (cnt == 0) {
            if (func_0028C9E8(0x17) == 0 || D_003F8CC8 != 0) {
                D_003F8CC8 = 0;
                return 3;
            }
            cnt = func_0028B808();
            if (D_003F8CC8 != 0) {
                D_003F8CC8 = 0;
                return 1;
            }
        }
        if (i >= n) {
            func_00288CC8(D_004000C0);
            return 2;
        }
        if (cnt == 1) {
            if (func_0028BE38(&a, &b, &c, buf, b20, b30) == 0) {
                D_003F8CC8 = 0;
                return 1;
            }
        } else {
            if (func_0028BD68(buf, &b, b20, &a) == 0) {
                goto fail;
            }
        }
        if (func_002896D0(i, cnt, a, b, buf, b20, b30) == 0) {
        fail:
            D_003F8CC8 = 0;
            return 2;
        }
        if (i != 0) {
            func_0028A4D8(D_003F91B8.cur ^ 1);
        }
        i++;
        cnt--;
        D_003F91B8.cur ^= 1;
    }
}
