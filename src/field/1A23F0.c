#include "common.h"
#include "slots.h"

typedef struct  {
    u32 *colours;
    s32 unk4;
    u16 unk8;
    u16 count;
} Palette;
extern u8 *gSaveData;
extern u8 *gFieldWorkBuffer;

s32 FieldAfsOpenRetry(s32, s32);
void FieldAfsReadStart(s32, s32, u8 *);
s32 FieldAfsGetState(s32);

/* loads the two palettes, and a copy of the first at a quarter of its colour */
void MenuLoadPalettes(void) {
    Palette palette;
    s32 i;
    (*((void (**)(s32)) njSetPaletteModeSlot))(6);
    if ((gSaveData[0x53E] & 0xF) != 2) {
        for (i = 0; i < 2; i++) {
            u8 *buffer = gFieldWorkBuffer;
            s32 file = FieldAfsOpenRetry(0xA1, i);
            FieldAfsReadStart(file, (*((s32 (**)(s32)) afsGetSectorsSlot))(file), buffer);
            while (FieldAfsGetState(file) != 3) {
            }
            (*((void (**)(s32)) afsCloseSlot))(file);
            buffer += 0xE;
            palette.count = *((u16 *) buffer);
            buffer += 2;
            palette.colours = (u32 *) buffer;
            (*((void (**)(s32, s16, u32 *)) njSetPaletteDataCurrentModeSlot))(i << 8, palette.count, palette.colours);
            if (i == 0) {
                s32 j;
                u16 count = palette.count;
                for (j = 0; j < 256; j++) {
                    u32 c = palette.colours[j];
                    palette.colours[j] = (((c & 0xFF000000) | (((c & 0xFF0000) >> 2) & 0xFF0000)) + ((c >> 2) & 0x3F00)) + ((c & 0xFF) >> 2);
                }
                (*((void (**)(s32, s16, u32 *)) njSetPaletteDataCurrentModeSlot))(0x200, palette.count, palette.colours);
            }
        }
        njSetPaletteBankNumG(0x89000001, 0);
        njSetPaletteBankNumG(0x89000002, 0);
        njSetPaletteBankNumG(0x89000003, 0);
        njSetPaletteBankNumG(0x89000004, 0);
    }
    njSetPaletteBankNumG(0x88000000, 0x10);
    njSetPaletteBankNumG(0x88000001, 0x10);
    njSetPaletteBankNumG(0x88000002, 0);
}
