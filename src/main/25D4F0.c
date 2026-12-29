#include "common.h"

extern void scePrintf(s32 *, s32);
extern s32 njVertexBuffer;
extern s32 D_003FD0C0;

void njSetVertexBuffer(void) {
    scePrintf(&D_003FD0C0, njVertexBuffer);
}
