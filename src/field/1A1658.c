#include "common.h"
#include "slots.h"

extern s8 D_002372B8; /* step */
extern s32 D_00246840[9];
extern u8 *D_0023A3AC;

void *FieldHeapAlloc(s32 size);
s32 FieldReadStart(s32 file, s32 part, void *(*alloc)(s32));
s32 FieldReadState(s32 request);
s32 FieldReadSectors(s32 request);
void *FieldReadData(s32 request);
s32 FieldReadFree(s32 request);
s32 FieldHeapFree(void *buffer);


/* Loads the nine parts of file 0xA4; returns 1 when done. */
s32 MenuCardLoadIcons(void) {
    s32 i;

    switch (D_002372B8) {
    case 0:
        D_002372B8++;
        break;
    case 1:
        for (i = 0; i < 9; i++) {
            D_00246840[i] = FieldReadStart(0xA4, i, FieldHeapAlloc);
        }
        D_002372B8++;
        break;
    default: {
        s32 request = D_00246840[D_002372B8 - 2];

        if (FieldReadState(request) == 2) {
            u8 *dest = D_0023A3AC + ((D_002372B8 - 2) << 11);
            s32 sectors = FieldReadSectors(request);
            void *data = FieldReadData(request);

            njMemCopy(dest, data, sectors << 11);
            FieldHeapFree(data);
            FieldReadFree(request);
            D_002372B8++;
        }
        break;
    }
    }
    if (D_002372B8 == 0xB) {
        D_002372B8 = 0;
        return 1;
    }
    return 0;
}
