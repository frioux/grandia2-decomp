#include "common.h"

void func_002A4820(void);
void func_002A57A0(void) {
    func_002A4820();
    __asm__ volatile("sync");
}
