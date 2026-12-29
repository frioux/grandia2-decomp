#include "common.h"

extern s32 njTextureBuffer;
extern s32 njTextureBufferSize;

void njInitTextureBuffer(s32 arg0, s32 arg1) {
    njTextureBuffer = arg0;
    njTextureBufferSize = arg1;
}
