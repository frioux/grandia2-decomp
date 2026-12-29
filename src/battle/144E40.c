#include "common.h"
#include "slots.h"

extern s32 btlArchiveBuffer;
extern s32 btlArchiveCount;
extern s32 btlArchiveBufferUsed;

s32 ArchiveOpen(s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_v1;
    afsLoadPartition(btlArchiveCount, arg0, btlArchiveBuffer + btlArchiveBufferUsed, arg1);
    temp_v1 = btlArchiveBufferUsed + afsGetPartitionState(btlArchiveCount);
    temp_a1 = btlArchiveCount;
    btlArchiveCount = temp_a1 + 1;
    btlArchiveBufferUsed = temp_v1;
    return temp_a1;
}
