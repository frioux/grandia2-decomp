#include "common.h"
#include "slots.h"
extern void CardUnmount(void);

void CardClosePort(void) {
    CardUnmount();
}

extern u8 *gCardFileList;
extern u8 *gCardSaveImage;
extern u8 *D_00187B30;
extern u8 *D_00187B34;
extern u8 *gCardBuffers;
extern void *TitleHeapAlloc(s32 size);

void CardAllocBuffers(void) {
    gCardBuffers = TitleHeapAlloc(0xC000);
    (*(void *(**)(void *, s32, s32))memsetSlot)(gCardBuffers, 0, 0xC000);
    {
        u8 *p = gCardBuffers;

        gCardFileList = p;
        p += 0x568;
        gCardSaveImage = p;
        p += 0x2404;
        D_00187B30 = p;
        p += 0xE88;
        D_00187B34 = p;
    }
}
