#include "common.h"

extern u32 movCurrentMovie;
extern void func_00256500(void);

void func_00256A58(void) {
    movCurrentMovie = 0xFFFFFFFF;
    func_00256500();
}
