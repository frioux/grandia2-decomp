#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk12B4E8Ref;

typedef struct Unk12B4E8 {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x24];
    Unk12B4E8Ref *ref;
    struct Unk12B4E8 *next;
} Unk12B4E8;

extern s32 envStage;
extern s32 EnvLightPickForBox(u8 *, s32);

void EnvStageGroundDraw(Unk12B4E8 *node, u8 *data) {
    for (;; data += 0x10) {
        if (EnvLightPickForBox(data, envStage) == 0) {
            njCnkEasyDrawModel(node->unk4);
        } else {
            (*(void (**)(s32))njCnkEasyMultiDrawModelSlot)(node->ref->unk4);
        }
        if (node->next == NULL) {
            return;
        }
        node = node->next;
    }
}
