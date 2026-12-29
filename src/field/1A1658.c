#include "common.h"
#include "slots.h"

extern s8 gMenuCardIconStep; /* step */
extern s32 gMenuReadRequests[9];
extern u8 *gMenuCardIcons;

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

    switch (gMenuCardIconStep) {
    case 0:
        gMenuCardIconStep++;
        break;
    case 1:
        for (i = 0; i < 9; i++) {
            gMenuReadRequests[i] = FieldReadStart(0xA4, i, FieldHeapAlloc);
        }
        gMenuCardIconStep++;
        break;
    default: {
        s32 request = gMenuReadRequests[gMenuCardIconStep - 2];

        if (FieldReadState(request) == 2) {
            u8 *dest = gMenuCardIcons + ((gMenuCardIconStep - 2) << 11);
            s32 sectors = FieldReadSectors(request);
            void *data = FieldReadData(request);

            njMemCopy(dest, data, sectors << 11);
            FieldHeapFree(data);
            FieldReadFree(request);
            gMenuCardIconStep++;
        }
        break;
    }
    }
    if (gMenuCardIconStep == 0xB) {
        gMenuCardIconStep = 0;
        return 1;
    }
    return 0;
}
