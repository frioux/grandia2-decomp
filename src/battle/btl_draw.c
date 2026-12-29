/* 2D drawing for the battle: scroll planes, triangles, polygons, sprites, projecting a point. */
#include "common.h"
#include "slots.h"
#include "btl_draw.h"
#include "btl_camera.h"

typedef struct {
    f32 m[29];
} Unk0010DD88;

extern s32 btlTextureMemory;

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

void BtlDrawTriangle2D(NJS_POINT2COL *list, s32 num, f32 z, u32 mode) {
    njDrawTriangle2D(list, num, z, mode);
}

void BtlDrawTriangle2DAspect(NJS_POINT2COL *list, s32 num, f32 z, u32 mode) {
    NJS_POINT2 *p = list->p;
    u32 count = list->num;
    u32 i;

    for (i = 0; i < count; i++) {
        p->y *= PIXEL_ASPECT;
        p++;
    }
    njDrawTriangle2D(list, num, z, mode);
}

void BtlDrawPolygon2D(NJS_POINT2COL *list, s32 num, f32 z, u32 mode) {
    njDrawPolygon2D(list, num, z, mode);
}

void BtlDrawPolygon2DAspect(NJS_POINT2COL *list, s32 num, f32 z, u32 mode) {
    NJS_POINT2 *p = list->p;
    u32 count = list->num;
    u32 i;

    for (i = 0; i < count; i++) {
        p->y *= PIXEL_ASPECT;
        p++;
    }
    njDrawPolygon2D(list, num, z, mode);
}

void BtlDrawSprite2D(BtlSprite *sprite, s32 n, f32 z, u32 mode) {
    njDrawSprite2D(sprite, n, z, mode);
}

void BtlDrawSprite2DAspect(BtlSprite *sprite, s32 n, f32 z, u32 mode) {
    BtlSprite copy = *sprite;

    copy.sy *= PIXEL_ASPECT;
    njDrawSprite2D(&copy, n, z, mode);
}

void UtilWorldToScreen(s32 matrix, NJS_VECTOR *point, f32 *out) {
    NJS_VECTOR from;
    NJS_VECTOR to;

    from.x = btlCameraShot.target.x - btlCameraShot.eye.x;
    from.y = btlCameraShot.target.y - btlCameraShot.eye.y;
    from.z = btlCameraShot.target.z - btlCameraShot.eye.z;
    to.x = point->x - btlCameraShot.eye.x;
    to.y = point->y - btlCameraShot.eye.y;
    to.z = point->z - btlCameraShot.eye.z;
    if (0.0f < (*(f32 (**)(NJS_VECTOR *, NJS_VECTOR *))njInnerProductSlot)(&from, &to)) {
        njProjectScreen(matrix, point, out);
    } else {
        out[1] = out[0] = 32767.0f;
    }
}

void BtlSetScreen(void) {
    (*(void (**)(void))njSetScreenSlot)();
}

void BtlDrawQuadOutlined(NJS_POINT2COL *quad, s32 outline, f32 z, f32 dx) {
    NJS_POINT2 pos[4];
    NJS_POINT2 *saved;
    s32 i;
    NJS_POINT2 *d;
    NJS_POINT2 *src;

    saved = quad->p;
    d = pos;
    src = saved;
    for (i = 3; i >= 0; i--) {
        d->x = src->x;
        d->y = src->y;
        src++;
        d++;
    }
    quad->p = pos;
    d = pos;
    for (i = 1; i >= 0; i--) {
        d->x += dx;
        d++;
    }
    njDrawTriangle2D(quad, 2, z, 0x80000062);
    if (outline != 0) {
        d = pos;
        for (i = 3; i >= 0; i--) {
            d->x += 1.0f;
            d++;
        }
        njDrawTriangle2D(quad, 2, z, 0x80000062);
        d = pos;
        for (i = 3; i >= 0; i--) {
            d->y += 1.0f;
            d++;
        }
        njDrawTriangle2D(quad, 2, z, 0x80000062);
        d = pos;
        for (i = 3; i >= 0; i--) {
            d->x -= 1.0f;
            d++;
        }
        njDrawTriangle2D(quad, 2, z, 0x80000062);
    }
    quad->p = saved;
}
