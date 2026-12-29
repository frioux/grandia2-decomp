#include "common.h"

extern void njExitTexture(void);

void exitAlert(void) {
    njExitTexture();
}

void func_00250C18(void) {
}

typedef struct {
    u8 b[0x14];
} Tex;
typedef struct {
    f32 x;
    f32 y;
    s32 unk8;
    f32 sx;
    f32 sy;
    s32 flags;
    void *list;
    Tex *tex;
} Sprite;
extern Tex sysAlertSpriteAnims[];
extern u8 sysAlertTexlist[];
extern Sprite sysAlertSprite;
extern void njDrawSprite2D(Sprite *, s32, s32, f32);

void drawAlert(s32 index) {
    sysAlertSprite.x = 64.0f;
    sysAlertSprite.y = 24.0f;
    sysAlertSprite.sx = 1.0f;
    sysAlertSprite.sy = 1.0f;
    sysAlertSprite.list = sysAlertTexlist;
    sysAlertSprite.tex = &sysAlertSpriteAnims[index];
    sysAlertSprite.flags = 0;
    njDrawSprite2D(&sysAlertSprite, 0, 1, -1500.0f);
}
