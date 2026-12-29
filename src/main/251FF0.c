#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x74];
} Unk401E20;

extern Unk401E20 gAfsPartitions[];

s32 afsGetPartitionState(s32 index) {
    return gAfsPartitions[index].unk4;
}
