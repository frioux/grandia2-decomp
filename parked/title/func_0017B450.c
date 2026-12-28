// Parked: score 120. Only the delay slot of the first allocation differs.
#include "common.h"
#include "slots.h"

typedef struct {
    u32 *clut;
    u8 unk4[6];
    u16 width;
} Image17B450;

extern s32 func_00184F48();
extern s32 func_00184FC0(s32, s32, u8 *);
extern s32 func_00185008();
extern u8 *func_00185278(s32);
extern s32 func_001852A0();

void func_0017B450(void) {
    u8 *buffers[2];
    Image17B450 image;
    s32 i;

    (*(s32 (**)(s32))njSetPaletteModeSlot)(6);
    for (i = 0; i < 2; i++) {
        s32 file = func_00184F48(0xA0, i + 2);
        s64 sectors = (*(s64 (**)(s32))func_00251FD8Slot)(file);
        u8 *p;

        buffers[i] = func_00185278(sectors * 2048);
        func_00184FC0(file, sectors, buffers[i]);
        while (func_00185008(file) != 3) {
        }
        (*(void (**)(s32))func_00251F70Slot)(file);
        p = buffers[i];
        p += 0xE;
        image.width = *(u16 *)p;
        p += 2;
        image.clut = (u32 *)p;
        (*(void (**)(s32, s32, u32 *))func_0025CFF0Slot)(i << 8, (s16)image.width, image.clut);
    }
    for (i = 0; i < 0x100; i++) {
        u32 c = image.clut[i];

        image.clut[i] = ((c & 0xFF000000) | (((c & 0xFF0000) >> 2) & 0xFF0000)) + ((c >> 2) & 0x3F00) + ((c & 0xFF) >> 2);
    }
    (*(void (**)(s32, s32, u32 *))func_0025CFF0Slot)(0x200, (s16)image.width, image.clut);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000001, 0);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000002, 0);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000003, 0);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000004, 0);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000005, 0x10);
    (*(void (**)(s32, s32))njSetPaletteBankNumGSlot)(0x89000006, 0);
    for (i = 0; i < 2; i++) {
        func_001852A0(buffers[i]);
    }
}
