#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 x;
    f32 y;
    s32 unk14;
    s32 unk18;
} Place;

typedef struct {
    Place place[5];
} Places;

extern Places D_00240198;
extern u16 D_002397EC;

void func_001BF0A0(Place *place, s32 arg);
void func_001BF8F8(Place *place, s32 arg);
void func_001B9070(void);

void func_001AD3F0(void) {
    Places places = D_00240198;

    switch (D_002397EC) {
    case 0:
        func_001BF0A0(&places.place[0], 0);
        func_001BF8F8(&places.place[4], 0);
        break;
    case 0x100:
    case 0x110:
    case 0x120:
        func_001BF0A0(&places.place[2], 0);
        func_001B9070();
        if (D_002397EC != 0x110) {
            func_001BF0A0(&places.place[1], 0);
        }
        break;
    case 0x130:
        func_001BF0A0(&places.place[2], 0);
        func_001BF0A0(&places.place[1], 0);
        func_001B9070();
        break;
    }
}
