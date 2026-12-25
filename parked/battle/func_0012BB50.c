#include "common.h"
#include "battle.h"

typedef struct {
    u8 bytes[8];
} Name12BB50;

typedef struct {
    u8 pad0[0x20C];
    Name12BB50 *picture;
} Given12BB50;

extern s32 D_00161800;
extern s32 gSpecialBattle;
extern Given12BB50 *D_00161804;
extern s32 D_0016563C;
extern void *D_00161878;
extern Name12BB50 D_0016D938;
extern u8 D_0016D928[];
extern s32 ArchiveRead(s32, s32, void *);

/* Loads the picture behind a battle, or takes the caller's. */
void func_0012BB50(void) {
    s32 header[12];

    if (D_00161800 != 0 && gSpecialBattle < 101) {
        if (D_00161804->picture != NULL) {
            D_0016D938 = *D_00161804->picture;
            return;
        }
        *(s32 *)&D_0016D938 = 0;
    } else if (D_0016563C < 0x80) {
        *(s32 *)&D_0016D938 = 0;
    } else if (ArchiveRead(8, D_0016563C, D_00161878) != 0) {
//{
        (*(void (**)(s32 *, void *, s32, s32, s32))0x100A18)(header, D_00161878, 0, 0, 0);
//|
        (*(s32 (**)(s32 *, void *, s32, s32, s32))0x100A18)(header, D_00161878, 0, 0, 0);
//}
//{
        (*(void (**)(u8 *, s32 *, s32, s32))0x100A20)(D_0016D928, header, 0, 0x40000000);
//|
        (*(s32 (**)(u8 *, s32 *, s32, s32))0x100A20)(D_0016D928, header, 0, 0x40000000);
//}
//{
        *(u8 **)&D_0016D938 = D_0016D928;
        ((s32 *)&D_0016D938)[1] = 1;
//|
        ((u8 **)&D_0016D938)[0] = D_0016D928;
        ((s32 *)&D_0016D938)[1] = 1;
//|
        {
            s32 *list = (s32 *)&D_0016D938;

            list[0] = (s32)D_0016D928;
            list[1] = 1;
        }
//}
        (*(void (**)(Name12BB50 *))0x10077C)(&D_0016D938);
    }
}
