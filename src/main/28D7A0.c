#include "common.h"

extern void func_00288CC8(s32 *);
extern s32 func_0028B918(s32);
extern s32 D_003F8CDC;
extern s32 D_003F8D6C;
typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Stream;
extern Stream *D_003F8E04;
extern Stream *D_003F8E08;
extern Stream *D_003F8E0C;
extern s32 D_00400188;
extern s32 D_004001A8;

s32 func_0028D7A0(s32 arg0) {
    s32 result;
    Stream *stream;

    if (D_003F8D6C == 3) {
        if (D_003F8CDC != 0) {
            func_00288CC8(&D_00400188);
            D_003F8CDC = 0;
        }
    }
    switch (D_003F8D6C) {
    case 3:
        stream = D_003F8E04;
        break;
    case 1:
        stream = D_003F8E08;
        break;
    case 2:
        stream = D_003F8E0C;
        break;
    default:
        stream = D_003F8E04;
        func_00288CC8(&D_004001A8);
        break;
    }
    result = func_0028B918(arg0);
    if (result != 0) {
        stream->unk28 = 1;
    }
    return result;
}
