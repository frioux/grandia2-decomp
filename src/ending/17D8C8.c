#include "common.h"

extern s32 *D_00182860;
extern s32 *D_00182868;
extern void *D_0018286C;

void func_0017D8C8(s32 *arg0) {
    D_00182860 = arg0;
    if (arg0 != 0) {
        D_00182868 = (s32 *) (((u8 *) arg0) + 4);
        D_0018286C = (s32 *) (((u8 *) arg0) + (*arg0));
    } else {
        D_00182868 = (s32 *) 0xFFFFFFFF;
        D_0018286C = (void *) 0xFFFFFFFF;
    }
    D_00182860 = (s32 *) 0xFFFFFFFF;
}
