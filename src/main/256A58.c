#include "common.h"

extern u32 D_0040A72C;
extern void func_00256500(void);

void func_00256A58(void) {
    D_0040A72C = 0xFFFFFFFF;
    func_00256500();
}
