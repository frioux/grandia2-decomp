/* score 135: the order the address high halves are loaded in (the buffer pointer's
   comes last on the disc). */
#include "common.h"

extern s32 D_00845C68;
extern s32 D_00844E88;
extern s32 D_00845980;
extern s32 D_00845984;
extern s32 D_00845988;
extern s32 D_00855780;
extern s32 D_008554F8;
extern s32 D_00845B48;
extern s32 D_008554FC;
extern s32 D_00845C78;
extern s32 D_0084DFC0;
extern s32 D_008459DC;
extern s32 D_00840380;
extern s32 D_00B891EC;
extern s32 D_00BB47B0;
extern s32 D_00BB5758;
extern s32 D_00BB5C10;
extern u8 D_00B37A80[];
extern u8 *D_00B72400;

void func_00269B50(void) {
    D_00845C68 = 0;
    D_00844E88 = 0;
    D_00845980 = 0;
    D_00845984 = 0;
    D_00845988 = 0;
    D_00B72400 = D_00B37A80;
    D_00855780 = 0;
    D_008554F8 = 0;
    D_00845B48 = 0;
    D_008554FC = 0;
    D_00845C78 = 0;
    D_0084DFC0 = 0;
    D_008459DC = 0;
    D_00840380 = 0;
    D_00B891EC = 0;
    D_00BB47B0 = 0;
    D_00BB5758 = 0;
    D_00BB5C10 = 0;
}
