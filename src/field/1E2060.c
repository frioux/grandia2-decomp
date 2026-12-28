#include "common.h"

extern void EvtAreaDebugDraw(s32);
extern void *D_00238EF8;

void EvtAreaDebugDrawAll(void) {
    int new_var;
    s32 var_s0;
    s32 var_s1;
    new_var = 0;
    var_s0 = new_var;
    if ((*((s32 *) (((u8 *) D_00238EF8) + new_var))) > new_var) {
        var_s1 = new_var;
        do {
            var_s0 += 1;
            EvtAreaDebugDraw((*((s32 *) (((u8 *) D_00238EF8) + 4))) + var_s1);
            var_s1 += 0x70;
        }
        while (var_s0 < (*((s32 *) (((u8 *) D_00238EF8) + new_var))));
    }
}
