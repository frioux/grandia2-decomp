#include "common.h"
#include "battle.h"

s32 func_0017C828(s32 handle, s32 sound) {
    SdPlayRequest request = { handle, sound, 0, 0, 0 };
    s32 error = mSdPlay(&request);

    if (error == 0) {
        return 0;
    }
    mSdStop(handle);
    return error;
}
