#include "common.h"
#include "field_msg.h"

extern u8 D_0023718E; /* cursor */
extern u8 D_0023718F; /* entries */
extern s16 D_00237190;
extern FieldPad *D_00239834;

typedef struct {
    s32 count;
    s32 value[1];
} List;

void PartyPickInput(List *list) {
    if (gMsg.id == MSG_NONE) {
        if (D_00239834->pressed & 0x40) {
            if ((s8)--D_0023718E < 0) {
                D_0023718E = D_0023718F - 1;
            }
        }
        if (D_00239834->pressed & 0x80) {
            if ((s8)++D_0023718E > (s8)D_0023718F - 1) {
                D_0023718E = 0;
            }
        }
        if (D_00239834->pressed & 4) {
            s32 v = list->value[(s8)D_0023718E] + 0x4800;
            D_00237190 = v;
        }
    }
}
