#include "common.h"
extern void MtxRotateXYZ(s32, s32, s32);

void MtxRotateVec(s32 *args) {
    MtxRotateXYZ(args[0], args[1], args[2]);
}
