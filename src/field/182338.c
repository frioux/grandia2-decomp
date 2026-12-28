#include "common.h"

extern u8 *func_001D5200(s32);
extern u8 *func_001F3BD0(s16);
extern u8 *func_0020D248(s32);
extern u8 *func_0020DD80(s32);

/* the model of a character, object or effect, by kind and number */
u8 *DebugFindModel(s32 kind, s32 id) {
    u8 *model;
    u8 *owner;

    switch (kind) {
    case 0:
        owner = func_0020D248(id);
        model = NULL;
        if (owner != NULL) {
            model = *(u8 **)(owner + 0x24);
        }
        break;
    case 1:
        owner = func_001D5200(id);
        model = NULL;
        if (owner != NULL) {
            model = *(u8 **)(owner + 0xC);
        }
        break;
    case 2:
        model = func_0020DD80(id);
        break;
    case 3:
        owner = func_001F3BD0(id);
        model = NULL;
        if (owner != NULL) {
            model = *(u8 **)(owner + 0x10);
        }
        break;
    }
    return model;
}
