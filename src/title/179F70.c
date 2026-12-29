#include "common.h"
#include "slots.h"

extern void func_001852A0(s32);
extern s32 gCardPorts;

void CardExit(void) {
    func_001852A0(gCardPorts);
    do {

    } while (mcCheckSync() != 0);
}
