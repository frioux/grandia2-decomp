#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Tex;
typedef struct  {
    u8 pad0[0x10];
    s16 tex;
    u8 pad12[2];
} Sprite;
typedef struct  {
    Tex *textures;
} List;
typedef struct  {
    u8 pad0[8];
    f32 depth;
    u8 padC[0xC];
    List *list;
    Sprite *sprites;
} Anim;
typedef struct  {
    Anim *anim;
    f32 depth;
    s32 attr;
} Arg;
extern void thSprite3DEntry(s32, s32, Arg *, List *);

void njDrawSprite3D(Anim *anim, s32 index, s32 attr) {
    Arg arg;
    f32 depth = anim->depth;
    Sprite *sprite = &anim->sprites[index];
    s32 tex = anim->list->textures[sprite->tex].unk8;

    arg.depth = depth;
    arg.anim = anim;
    arg.attr = attr;
    thSprite3DEntry(tex, index, &arg, anim->list);
}
