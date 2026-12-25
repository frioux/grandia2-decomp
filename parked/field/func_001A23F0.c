/* PARKED at score 60: one load of the palette pointer comes one instruction
 * early before the darkening loop. */
#include "common.h"

typedef struct  {
    u32 *colours;
    s32 unk4;
    u16 unk8;
    u16 count;
} Palette;
extern u8 *D_0023A358;
extern u8 *D_0023A3D4;

s32 func_00207A38(s32, s32);
void func_00207AB0(s32, s32, u8 *);
s32 func_00207AF8(s32);

void func_001A23F0(void) {
    Palette palette;
    s32 i;
    (*((void (**)(s32)) 0x1009E8))(6);
    if ((D_0023A358[0x53E] & 0xF) != 2) {
        for (i = 0; i < 2; i++) {
            u8 *buffer = D_0023A3D4;
            s32 file = func_00207A38(0xA1, i);
            func_00207AB0(file, (*((s32 (**)(s32)) 0x100018))(file), buffer);
            while (func_00207AF8(file) != 3) {
            }
            (*((void (**)(s32)) 0x100004))(file);
            buffer += 0xE;
            palette.count = *((u16 *) buffer);
            buffer += 2;
            palette.colours = (u32 *) buffer;
            (*((void (**)(s32, s16, u32 *)) 0x1009E4))(i << 8, palette.count, palette.colours);
            if (i == 0) {
                u32 *p = palette.colours;
                s32 j;
                u16 count = palette.count;
                do {
                }
                while (0);
                for (j = 0; j < 256; j++) {
                    u32 c = *p;
                    *p = (((c & 0xFF000000) | (((c & 0xFF0000) >> 2) & 0xFF0000)) + ((c >> 2) & 0x3F00)) + ((c & 0xFF) >> 2);
                    p++;
                }
                (*((void (**)(s32, s16, u32 *)) 0x1009E4))(0x200, palette.count, palette.colours);
            }
        }
        (*((void (**)(u32, s32)) 0x1009E0))(0x89000001, 0);
        (*((void (**)(u32, s32)) 0x1009E0))(0x89000002, 0);
        (*((void (**)(u32, s32)) 0x1009E0))(0x89000003, 0);
        (*((void (**)(u32, s32)) 0x1009E0))(0x89000004, 0);
    }
    (*((void (**)(u32, s32)) 0x1009E0))(0x88000000, 0x10);
    (*((void (**)(u32, s32)) 0x1009E0))(0x88000001, 0x10);
    (*((void (**)(u32, s32)) 0x1009E0))(0x88000002, 0);
}
