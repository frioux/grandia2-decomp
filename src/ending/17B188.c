#include "common.h"
#include "slots.h"

extern s32 func_001793F8(void);
extern void func_00178CC0(void);

void func_0017B188(s32 a, s32 b, s32 c, s32 d) {
    while (1) {
        if (func_001793F8() == 1) {
            func_00178CC0();
        }
        if (!afsLoadPartition(a, b, c, d)) {
            return;
        }
        if (func_001793F8() == 1) {
            func_00178CC0();
        }
    }
}
