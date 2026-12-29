#include "common.h"
#include "slots.h"

extern s32 gFieldTexList;

void FieldTexListInit(void) {
    njGarbageTexture(gFieldTexList, 0x200);
}
