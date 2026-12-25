#include "common.h"
#include "battle.h"

typedef struct {
    u8 *pieces;
    s32 type;
    u8 pad8[0x18];
} Spark120D78;

extern Spark120D78 D_16D4E8[];
extern u8 D_00161AC0[];
extern u8 D_00167750[];
extern u32 __fixunssfsi(f32);
extern void func_001191E8(f32 *, void *, f32, f32, f32, f32);

/* Draws the eight pieces of one spark. */
void func_00120D78(s32 group) {
    f32 colour[8];
    Spark120D78 *spark;
    s32 *kind;
    f32 *piece;
    s32 i;

    (*(void (**)(u8 *))0x100A14)(D_00161AC0);
    (*(void (**)(s32))0x100884)(1);
    (*(void (**)(s32, u32))0x1009F4)(0, 0);
    spark = &D_16D4E8[group];
    kind = &D_16D4E8[group].type;
    colour[1] = 1.0f;
    colour[0] = 1.0f;
    colour[2] = 0.0f;
    colour[3] = 0.0f;
    piece = (f32 *)(spark->pieces + 4);
    for (i = 7; i >= 0; i--) {
        s32 type = *kind + 7;

        (*(void (**)(s32, u32))0x1009F4)(type, (__fixunssfsi(piece[0] * 4278190080.0f) & 0xFF000000) | 0xFFFFFF);
        func_001191E8(colour, D_00167750, piece[2], piece[3], piece[4], 0.0f);
        piece += 8;
    }
    (*(void (**)(void))0x100880)();
}
