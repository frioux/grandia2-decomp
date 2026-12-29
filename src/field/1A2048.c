#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    s32 errors[3];
} Status;

extern s32 gFieldTexList;

/* loads a texture list, trying up to eleven times; -1 on an error */
s32 MenuLoadTexture(s32 texList) {
    Status *status = (*(Status * (**)(void))njGetTextureLoadStatusSlot)();
    s32 tries = 0;
    s32 result;

    while (1) {
        result = njLoadTexture(texList);
        if (status->errors[0] != 0) {
            return -1;
        }
        if (status->errors[1] != 0) {
            return -1;
        }
        if (status->errors[2] != 0) {
            return -1;
        }
        tries++;
        if (result != -1 || tries >= 0xB) {
            break;
        }
    }
    njGarbageTexture(gFieldTexList, 0x200);
    return result;
}
