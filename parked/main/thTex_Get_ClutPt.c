#include "common.h"

extern u32 D_003E98A0;
extern char D_003FE610[];
extern void func_002A6A80(char *);

u32 thTex_Get_ClutPt(s32 bits, u32 i) {
    if (bits == 0x14) {
        func_002A6A80(D_003FE610);
        return D_003E98A0;
    }
    return (&D_003E98A0)[(s32)i >> 4];
}
