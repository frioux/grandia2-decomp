/* Score 1990, same size: the registers of the two animation lists and the order of the last bar's arguments differ. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    NJS_TEXANIM anim[3];
} PageAnims;

typedef struct {
    s32 length[4][2]; /* letters in each row's choices */
} Lengths;

extern MenuWindow D_00240A98;
extern PageAnims D_00240AB8;
extern Lengths D_00240AF8;
extern NJS_TEXANIM D_002410E0[];
extern s32 D_00237368;
extern s32 D_00246868[4];
extern void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBCC8(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001BBD20(s32 n, f32 x, f32 y);
extern void func_001BBEA8(s32 width, s32 height, f32 x, f32 y);

/* the settings page: four rows of two choices, and the frames round them */
void func_001B4A48(void) {
    MenuWindow window = D_00240A98;
    PageAnims anims = D_00240AB8;
    Lengths lengths = D_00240AF8;
    s32 row = D_00237368;
    s32 i;

    func_001BBCC8(D_002410E0, 32, window.x + 88.0f, window.y + 16.0f);
    if (row == 0) {
        func_001BBCC8(D_002410E0, 32, window.x + 375.0f, window.y + 324.0f);
    }
    func_001BBD20(7, 32.0f, 40.0f);
    func_001BBC70(anims.anim, 1, 70.0f, 44.0f);
    anims.anim[2].texid = 1;
    for (i = 0; i < 4; i++) {
        func_001BBC70(anims.anim, 2, window.x + 8.0f, window.y + 16.0f + i * 72.0f);
        anims.anim[2].texid++;
        func_001BBC70(anims.anim, 2, window.x + 8.0f, window.y + 40.0f + i * 72.0f);
        anims.anim[2].texid++;
        func_001BBC70(anims.anim, 2, window.x + 280.0f, window.y + 28.0f + i * 72.0f);
        anims.anim[2].texid++;
        func_001BBEA8(lengths.length[i][D_00246868[i]] * 12, 24, window.x + 280.0f + D_00246868[i] * 12 * (lengths.length[i][0] + 1), window.y + 28.0f + i * 72);
    }
    func_001BBEA8(192, 48, window.x + 8.0f, window.y + 16.0f + row * 72);
}
