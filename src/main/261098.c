#include "common.h"

typedef struct {
    u8 bytes[0x14];
} Unk261098;

extern Unk261098 D_00820BD8[];
extern void func_0027C540(Unk261098 *);
extern s32 func_0027C368(void *);
extern s32 D_820BD8;

void func_00261098(s32 index) {
    func_0027C540(&D_00820BD8[index]);
}

s32 func_002610B0(s32 arg0) {
    return func_0027C368((s32 *) ((arg0 * 0x14) + ((u8 *) (&D_820BD8))));
}
