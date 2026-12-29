/* Archive partitions, loaded one after another into one directory buffer. */
#include "common.h"
#include "slots.h"

extern s32 gArchiveDirectory;
extern s32 gArchiveNextPartition;
extern s32 gArchiveDirectorySize;

/* loads the directory of one more archive; returns its partition number */
s32 ArchiveOpen(s32 name, s32 files) {
    s32 size;
    s32 partition;

    afsLoadPartition(gArchiveNextPartition, name, gArchiveDirectory + gArchiveDirectorySize, files);
    size = gArchiveDirectorySize + afsGetPartitionState(gArchiveNextPartition);
    partition = gArchiveNextPartition;
    gArchiveNextPartition = partition + 1;
    gArchiveDirectorySize = size;
    return partition;
}
