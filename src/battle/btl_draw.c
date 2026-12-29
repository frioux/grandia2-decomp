/* 2D drawing for the battle: scroll planes, triangles, polygons, sprites, projecting a point. */
#include "common.h"
#include "slots.h"

#define DRAW (*(void (**)(Sprite0010E198 *, s32, f32, s32))njDrawTriangle2DSlot)

typedef struct {
    f32 m[29];
} Unk0010DD88;

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

typedef struct {
    TexCoord *coords;
    s32 unk4;
    s32 unk8;
    u32 count;
} CoordList;

typedef struct {
    s32 unk0[4];
    f32 height;
    s32 unk14[3];
} Unk10E000;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec0010E080;

typedef struct {
    u8 pad0[0x14];
    Vec0010E080 eye;
    Vec0010E080 origin;
} Camera0010E080;

typedef struct {
    f32 x;
    f32 y;
} Vec0010E198;

typedef struct {
    Vec0010E198 *pos;
} Sprite0010E198;

extern s32 btlTextureMemory;
extern Camera0010E080 btlCameraShot;

void BtlGraphicsInit(void) {
    njReleaseTextureAll();
    njChangeSystem(0x38, 0, 1);
    njSetAspect(1.0f, 0.91f);
    njInitVertexBuffer(0xFFFA0000, 0x8000, 0x40000, 0x8000, 0);
    njInitTexture(btlTextureMemory, 0x100);
    func_0025E270();
    func_0025E2A0(3);
    njInitPrint(0, 0, 0);
    (*((void (**)(s32)) njPrintSizeSlot))(0xE);
}

void BtlDrawScroll(void) {
    (*(void (**)(void))njDrawScrollSlot)();
}

void BtlDrawScrollAspect(Unk0010DD88 *src) {
    Unk0010DD88 copy = *src;

    copy.m[12] *= 0.91f;
    copy.m[14] *= 0.91f;
    copy.m[6] *= 0.91f;
    copy.m[17] *= 0.91f;
    (*(void (**)(Unk0010DD88 *))njDrawScrollSlot)(&copy);
    NO_TAIL_CALL();
}

void BtlDrawTriangle2D(void) {
    (*(void (**)(void))njDrawTriangle2DSlot)();
}

void BtlDrawTriangle2DAspect(CoordList *list, s32 arg1, s32 arg2) {
    TexCoord *c = list->coords;
    u32 n = list->count;
    u32 i;

    for (i = 0; i < n; i++) {
        c->v *= 0.91f;
        c++;
    }
    (*(void (**)(CoordList *, s32, s32))njDrawTriangle2DSlot)(list, arg1, arg2);
    NO_TAIL_CALL();
}

void BtlDrawPolygon2D(void) {
    (*(void (**)(void))njDrawPolygon2DSlot)();
}

void BtlDrawPolygon2DAspect(CoordList *list, s32 arg1, s32 arg2) {
    TexCoord *c = list->coords;
    u32 n = list->count;
    u32 i;

    for (i = 0; i < n; i++) {
        c->v *= 0.91f;
        c++;
    }
    (*(void (**)(CoordList *, s32, s32))njDrawPolygon2DSlot)(list, arg1, arg2);
    NO_TAIL_CALL();
}

void BtlDrawSprite2D(void) {
    (*(void (**)(void))njDrawSprite2DSlot)();
}

void BtlDrawSprite2DAspect(Unk10E000 *p, s32 arg1, s32 arg2) {
    Unk10E000 copy = *p;

    copy.height *= 0.91f;
    (*(void (**)(Unk10E000 *, s32, s32))njDrawSprite2DSlot)(&copy, arg1, arg2);
    NO_TAIL_CALL();
}

void UtilWorldToScreen(void *arg0, Vec0010E080 *point, f32 *out) {
    Vec0010E080 from;
    Vec0010E080 to;

    from.x = btlCameraShot.eye.x - btlCameraShot.origin.x;
    from.y = btlCameraShot.eye.y - btlCameraShot.origin.y;
    from.z = btlCameraShot.eye.z - btlCameraShot.origin.z;
    to.x = point->x - btlCameraShot.origin.x;
    to.y = point->y - btlCameraShot.origin.y;
    to.z = point->z - btlCameraShot.origin.z;
    if (0.0f < (*(f32 (**)(Vec0010E080 *, Vec0010E080 *))njInnerProductSlot)(&from, &to)) {
        njProjectScreen(arg0, point, out);
    } else {
        out[1] = out[0] = 32767.0f;
    }
}

void BtlSetScreen(void) {
    (*(void (**)(void))njSetScreenSlot)();
}

void BtlDrawQuadOutlined(Sprite0010E198 *sprite, s32 outline, f32 z, f32 dx) {
    Vec0010E198 pos[4];
    Vec0010E198 *saved;
    s32 i;
    Vec0010E198 *d;
    Vec0010E198 *src;

    saved = sprite->pos;
    d = pos;
    src = saved;
    for (i = 3; i >= 0; i--) {
        d->x = src->x;
        d->y = src->y;
        src++;
        d++;
    }
    sprite->pos = pos;
    d = pos;
    for (i = 1; i >= 0; i--) {
        d->x += dx;
        d++;
    }
    DRAW(sprite, 2, z, 0x80000062);
    if (outline != 0) {
        d = pos;
        for (i = 3; i >= 0; i--) {
            d->x += 1.0f;
            d++;
        }
        DRAW(sprite, 2, z, 0x80000062);
        d = pos;
        for (i = 3; i >= 0; i--) {
            d->y += 1.0f;
            d++;
        }
        DRAW(sprite, 2, z, 0x80000062);
        d = pos;
        for (i = 3; i >= 0; i--) {
            d->x -= 1.0f;
            d++;
        }
        DRAW(sprite, 2, z, 0x80000062);
    }
    sprite->pos = saved;
}
