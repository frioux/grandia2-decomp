#include "common.h"

extern void MdlPoolSelect(s32 *);
extern s32 VuMtxMul(s32, s32);
extern s32 D_0023A1F0;

s32 func_0020ECD0(s32 arg0, s32 arg1) {
    MdlPoolSelect(&D_0023A1F0);
    return VuMtxMul(arg0, arg1);
}

extern s32 *MdlPoolGetModel(s32);

s32 *func_0020ED18(s32 id) {
    s32 i = 0;
    s32 *item;

    MdlPoolSelect(&D_0023A1F0);
    while ((item = MdlPoolGetModel(i)) != 0) {
        i++;
        if (*item == id) {
            return item;
        }
    }
    return 0;
}
