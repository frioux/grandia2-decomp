#include "common.h"

typedef struct {
    u8 bytes[0x14];
} Unk261098;

extern Unk261098 D_00820BD8[];
extern void func_0027C540(Unk261098 *);

void func_00261098(s32 index) {
    func_0027C540(&D_00820BD8[index]);
}
