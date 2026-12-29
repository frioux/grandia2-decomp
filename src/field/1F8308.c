#include "common.h"
#include "slots.h"

extern void func_002148B8(s32);

void FieldSystemShutdown(void) {
    gdFsFinish();
    syRtcFinish();
    pdExitPeripheral();
    njExitSystem();
    syMallocFinish();
    syHwFinish();
    func_002148B8(0xF);
}
