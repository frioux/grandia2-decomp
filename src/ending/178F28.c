#include "common.h"
#include "slots.h"

extern s32 gArchiveDirectory;
extern s32 gArchiveNextPartition;
extern s32 gArchiveDirectorySize;

s32 ArchiveOpen(s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_v1;
    afsLoadPartition(gArchiveNextPartition, arg0, gArchiveDirectory + gArchiveDirectorySize, arg1);
    temp_v1 = gArchiveDirectorySize + afsGetPartitionState(gArchiveNextPartition);
    temp_a1 = gArchiveNextPartition;
    gArchiveNextPartition = temp_a1 + 1;
    gArchiveDirectorySize = temp_v1;
    return temp_a1;
}
