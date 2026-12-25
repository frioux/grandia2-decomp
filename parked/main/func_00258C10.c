/* 435: the disc copies attr to another register and stores it in the call's delay slot. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Tex;
typedef struct {
    u8 pad0[0x10];
    s16 tex;
    u8 pad12[2];
} Sprite;
typedef struct {
    Tex *textures;
} List;
typedef struct {
    u8 pad0[8];
    f32 depth;
    u8 padC[0xC];
    List *list;
    Sprite *sprites;
} Anim;
typedef struct {
    Anim *anim;
    f32 depth;
    s32 attr;
} Arg;
extern void func_00266A08(s32, s32, Arg *, List *);

void func_00258C10(Anim *anim, s32 index, s32 attr) {
    Arg arg;
    Tex *t = &anim->list->textures[anim->sprites[index].tex];

    arg.depth = anim->depth;
    arg.anim = anim;
    arg.attr = attr;
    func_00266A08(t->unk8, index, &arg, anim->list);
}
