#include "common.h"

extern s32 func_00278470();
extern s32 func_00288360(s32);

s32 func_00278598(s32 arg0) {
    s32 result = 0;

    if (func_00278470(arg0) == 0) {
        result = func_00288360(arg0) != 0;
    }
    return result;
}

typedef struct  {
    s32 unk0[0x12];
    u8 mpeg[0x60];
    s32 unkA8;
} S;
typedef struct  {
    s32 unk0[4];
    volatile s32 count;
} Q;
extern Q D_003F3680;
extern s32 func_00278C88(u8 *);
extern s32 func_00279C20(Q *);
extern s32 sceMpegGetPicture(S *);
extern s32 func_00277CB8(void);
extern s32 func_00278420(S *, s32);

void func_002785E0(S *s) {
    func_00278C88(((u8 *) s) + 0x48);
    func_00279C20(&D_003F3680);
    sceMpegGetPicture(s);
    while ((D_003F3680.count != 0) && (s->unkA8 != 1)) {
        func_00277CB8();
    }
    func_00278420(s, 3);
}
