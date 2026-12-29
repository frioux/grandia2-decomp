#include "common.h"
#include "slots.h"

extern void BtlTexCreateBlank();
extern s32 btlScreenTexName;
extern s32 btlScreenTexList;

void BtlScreenTexCreate(void) {
    njCalcTexture(1);
    BtlTexCreateBlank(&btlScreenTexName, &btlScreenTexList, 0x200, 0x200, 0);
}
