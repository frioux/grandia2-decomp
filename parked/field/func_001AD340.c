/* PARKED at score 120: the frame is set up one instruction later on the disc. */
#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 x;
    f32 y;
    s32 unk14;
    s32 unk18;
} Place;
typedef struct  {
    u8 pad0[0x10];
    s16 unk10;
} Cursor;
extern Place D_00240178;
extern s32 D_00237944;
extern s8 D_002425C8[];
extern Cursor D_00237A88;

s32 MenuTutorialDraw(void);
s32 MenuDrawTextCell(Cursor *cursor, s32 arg, f32 x, f32 y);

void MenuTopDrawPage(void) {
    Place place = D_00240178;
    s32 index = D_002425C8[D_00237944];
    MenuTutorialDraw();
    if (index < 0) {
        index = 0;
    }
    if (index >= 8) {
        index = 0;
    }
    D_00237A88.unk10 = index;
    MenuDrawTextCell(&D_00237A88, 0, place.x, place.y);
}
