#include "common.h"

s32 func_0028D7A0(s32, s32);
void func_0028D880(s32, s32);
s32 func_0028CE78(void);
void func_00288490(s32);
s32 func_0028D938(s32);
extern s32 D_003F8CC4;
extern s32 D_003F8CDC;
extern s32 D_003F8D6C;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad[0xAC - 0xC];
    s32 fAC;
    u8 pad2[0xD4 - 0xB0];
    s32 fD4;
} St;
typedef struct {
    u8 pad[8];
    s32 f8;
    u8 pad2[0x40 - 0xC];
    St *f40;
} Obj;
s32 func_00288A60(Obj *);
s32 func_002888F0(Obj *arg0, s32 arg1, s32 arg2) {
    s32 flag;
    s32 ret;
    s32 t;
    s32 t2;
    St *st;

    flag = 0;
    st = arg0->f40;
    D_003F8CDC = 0;
    if (arg2 == -1 || arg1 < arg2) {
        flag = 1;
    }
    if (st->f8 == 0) {
        arg0->f8 = 0;
        st->f8 = 1;
    }
    if (func_0028D938(0) != 0 && flag != 0) {
        func_0028D7A0(D_003F8CC4, st->f4);
    }
    D_003F8CDC = 1;
    if (func_0028CE78() == 0) {
        func_00288A60(arg0);
        st->f0 = 1;
        return 0;
    }
    t = (st->fD4 != 1) ? 1 : 2;
    if (D_003F8D6C != t) {
        return -1;
    }
    ret = 0;
    t2 = 0;
    if (func_0028D938(1) != 0) {
        t2 = 1;
    }
    if (t2 != 0 && flag != 0) {
        if (func_0028D7A0(D_003F8CC4, st->f4) != 0) {
            ret = 1;
        }
    }
    func_0028D880(D_003F8CC4, st->f4);
    D_003F8CDC = 0;
    arg0->f8 = D_003F8CC4 - st->fAC;
    D_003F8CC4++;
    st->f4++;
    if (flag == 0) {
        func_00288490(arg0);
    }
    return ret;
}
