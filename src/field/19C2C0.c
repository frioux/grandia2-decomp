#include "common.h"
#include "field_msg.h"

extern SndManager gSndManager;

SndEmitter *SndGetEmitter(s32 index) {
    if (index < 0 || index >= gSndManager.emitterCount) {
        return NULL;
    }
    return &gSndManager.emitters[index];
}
