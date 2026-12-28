#include "common.h"

s32 func_0028D7A0(s32, s32);
void func_0028D880(s32, s32);
void func_00288490(s32);
s32 func_0028D938(s32);
extern s32 D_003F8CC4;
extern s32 D_003F8CDC;
extern s32 D_003F8D6C;
typedef struct {
    u8 pad0[4];
    s32 unk4;
    s32 unk8;
    u8 padC[0xA0];
    s32 unkAC;
} Sub;
typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x34];
    Sub *sub;
} Obj;
s32 func_00288788(Obj *arg0, s32 arg1, s32 arg2) {
    s32 ret;
    s32 flag;
    s32 t;
    s32 r;
    Sub *sub;

    flag = 0;
    sub = arg0->sub;
    if (!(arg2 != -1 && arg1 >= arg2)) {
        if (sub->unk8 == 0) {
            arg0->unk8 = 0;
            sub->unk8 = 1;
        }
        r = func_0028D938(0); t = 0; if (r != 0) t = func_0028D7A0(D_003F8CC4, sub->unk4) != 0; ret = t;
    } else {
        ret = func_0028D938(0);
        func_00288490(arg0);
        flag = 1;
    }
    func_0028D880(D_003F8CC4, sub->unk4);
    if (D_003F8D6C != 3 && flag == 0) {
        D_003F8CDC = D_003F8CDC == 0;
    }
    arg0->unk8 = D_003F8CC4 - sub->unkAC;
    if (D_003F8CDC == 0) {
        D_003F8CC4++;
        sub->unk4++;
    }
    return ret;
}
