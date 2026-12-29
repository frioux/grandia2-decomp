/* Drawing in the menu's own scale: shapes, sprites, numbers and colours. */
#include "common.h"
#include "field_menu.h"
#include "field_draw.h"
#include "slots.h"

#define njDrawTriangle2DFn (((void (**)(NJS_POINT2COL *, s32, f32, u32))njDrawTriangle2DSlot)[0])
#define mMemCopy32 (((void (**)(s32 *, void *, s32))njMemCopy32Slot)[0])

typedef struct {
    u8 unk0[0x14];
    f32 x0;
    f32 y0;
    u8 unk1C[0x10];
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    s32 unk3C;
    f32 x3;
    f32 y3;
    u8 unk48[0x2C];
} QuadTextureEx;

/* a number to draw with the menu's digit sprites */
typedef struct {
    u8 b;
    u8 g;
    u8 r;
    u8 a;
} __attribute__((aligned(4))) Color;

typedef struct {
    u8 unk0[0x10];
} Clock;

typedef struct {
    u32 tag;
    u8 *data;
    u32 unk8;
} Chunk;

typedef struct {
    s32 count;
    Chunk chunks[1];
} ChunkList;

typedef struct {
    s32 unk0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
} QuadTexture;

extern void MenuMemberPanelsMove();
extern void MenuDrawMemberPanels();
extern s32 gMenuMemberPanelFlags;
extern NJS_TEXANIM gMenuNumberAnim[];
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gMenuTexList;
extern const NJS_TEXANIM gMenuNumberThinAnim;
extern const NJS_TEXANIM gMenuNumberWideAnim;
extern s32 FldIntToDigits(s32 value, u8 *out, s32 length);
extern s32 FldIntToDigitsN(s32 value, u8 *out, s32 length);
extern Clock gFieldStartDate;
extern s32 gPlayTimeSessionSeconds;
extern void *FieldHeapAlloc(s32 size);
extern s32 FieldHeapFree(void *block);
extern u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern s32 FieldReadSectors(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadFree(s32 read);
extern s32 FileChunkParse(void *data, s32 sectors, s32 arg);
extern s32 MenuMemberPanelsShow(s32 arg);
extern s32 MenuMemberPanelSetState(s32 a, s32 b, s32 c);
extern s8 gMenuPackStep;
extern u8 *gMenuPackModelChunk;
extern s32 gMenuPackRead;
extern ChunkList *gMenuPackChunks;
extern void *gMenuPackData;
extern s32 gFieldWorkBuffer;
extern MenuWindow gMenuWindowSlots[];

void MenuDrawNumberEx(NJS_SPRITE *sprite, MenuNumber *number);

/* moves the member panels for a frame */
void MenuMemberPanelsUpdate(void) {
    MenuMemberPanelsMove();
    MenuDrawMemberPanels();
}

/* draws the member panels if they are up */
void MenuMemberPanelsRedraw(void) {
    s32 temp_new;
    temp_new = gMenuMemberPanelFlags & 0x1000;
    if ((!temp_new) && (gMenuMemberPanelFlags & 4)) {
        MenuDrawMemberPanels();
    }
}

/* a scrolled texture at the menu's scale */
void DrawScrollScaled(QuadTextureEx *quad) {
    QuadTextureEx copy = *quad;
    f32 x = gScreenScale[gScreenScaleIndex].x;
    f32 y = gScreenScale[gScreenScaleIndex].y;

    copy.x1 *= x;
    copy.x2 *= x;
    copy.x0 *= x;
    copy.x3 *= x;
    copy.y1 *= y;
    copy.y2 *= y;
    copy.y0 *= y;
    copy.y3 *= y;
    (*(void (**)(QuadTextureEx *))njDrawScrollSlot)(&copy);
}

/* the same with sprite heights */
void DrawScrollScaledSpriteY(QuadTextureEx *quad) {
    QuadTextureEx copy = *quad;
    f32 x = gScreenScale[gScreenScaleIndex].x;
    f32 y = gScreenScale[gScreenScaleIndex].spriteY;

    copy.x1 *= x;
    copy.x2 *= x;
    copy.x0 *= x;
    copy.x3 *= x;
    copy.y1 *= y;
    copy.y2 *= y;
    copy.y0 *= y;
    copy.y3 *= y;
    (*(void (**)(QuadTextureEx *))njDrawScrollSlot)(&copy);
}

/* triangles at the menu's scale */
void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].y;

        p->x *= x;
        p->y *= y;
        p++;
    }
    (*(void (**)(NJS_POINT2COL *, s32, f32, u32))njDrawTriangle2DSlot)(poly, n, pri, attr);
}

/* the same with sprite heights */
void DrawTriangle2DScaledSpriteY(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].spriteY;

        p->x *= x;
        p->y *= y;
        p++;
    }
    (*(void (**)(NJS_POINT2COL *, s32, f32, u32))njDrawTriangle2DSlot)(poly, n, pri, attr);
}

/* a screen-scaled triangle, drawn again around itself to thicken it */
void DrawTriangle2DOutlineScaled(NJS_POINT2COL *poly, s32 thick, f32 pri, f32 offset) {
    NJS_POINT2 points[4];
    f32 *scale = &gScreenScale[0].x;
    f32 sx = scale[gScreenScaleIndex * 5];
    f32 sy = (&gScreenScale[0].x)[gScreenScaleIndex * 5 + 1];
    NJS_POINT2 *source = poly->p;
    NJS_POINT2 *to;
    NJS_POINT2 *from;
    s32 i;

    for (i = 0, from = source, to = points; i < 4; i++, to++, from++) {
        to->x = from->x * sx;
        to->y = from->y * sy;
    }
    poly->p = points;
    for (i = 0, to = points; i < 2; i++, to++) {
        to->x += offset;
    }
    njDrawTriangle2DFn(poly, 2, pri, 0x80000062);
    if (thick != 0) {
        for (i = 0, to = points; i < 4; i++, to++) {
            to->x += 1.0f;
        }
        njDrawTriangle2DFn(poly, 2, pri, 0x80000062);
        for (i = 0, to = points; i < 4; i++, to++) {
            to->y += 1.0f;
        }
        njDrawTriangle2DFn(poly, 2, pri, 0x80000062);
        for (i = 0, to = points; i < 4; i++, to++) {
            to->x -= 1.0f;
        }
        njDrawTriangle2DFn(poly, 2, pri, 0x80000062);
    }
    poly->p = source;
}

/* a polygon at the menu's scale */
void DrawPolygon2DScaled(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].y;

        p->x *= x;
        p->y *= y;
        p++;
    }
    njDrawPolygon2D(poly, n, pri, attr);
}

/* the same with sprite heights */
void DrawPolygon2DScaledSpriteY(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].spriteY;

        p->x *= x;
        p->y *= y;
        p++;
    }
    njDrawPolygon2D(poly, n, pri, attr);
}

/* a sprite as it is */
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;

    njDrawSprite2D(&copy, n, pri, attr);
}

/* draws a sprite whose place and size are for a 640 by 480 screen */
void DrawSpriteScaled(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;
    copy.p.x *= gScreenScale[gScreenScaleIndex].x;
    copy.sx *= gScreenScale[gScreenScaleIndex].x;
    copy.p.y *= gScreenScale[gScreenScaleIndex].spriteY;
    copy.sy *= gScreenScale[gScreenScaleIndex].spriteY;
    njDrawSprite2D(&copy, n, pri, attr);
}

/* screen coordinates back to the menu's */
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out) {
    f32 x;
    f32 y;

    (*(void (**)(void *, void *, NJS_POINT2 *))njProjectScreenSlot)(a, b, out);
    x = gScreenScale[gScreenScaleIndex].x;
    y = gScreenScale[gScreenScaleIndex].spriteY;
    out->x /= x;
    out->y /= y;
}

void DrawQuadTexture(QuadTexture *quad, f32 pri) {
    quad->x1 *= gScreenScale[gScreenScaleIndex].x;
    quad->x2 *= gScreenScale[gScreenScaleIndex].x;
    quad->y1 *= gScreenScale[gScreenScaleIndex].y;
    quad->y2 *= gScreenScale[gScreenScaleIndex].y;
    /* pri is not passed on: it is still in its register. */
    (*(void (**)(QuadTexture *))njSetScreenSlot)(quad);
}

/* the decimal digits of a value, and how many */
s32 SplitDigits(s32 value, u8 *digits) {
    s32 three;
    s32 small;
    s32 rest = value;

    digits[3] = 0;
    digits[2] = 0;
    digits[1] = 0;
    digits[0] = 0;
    if (value >= 1000) {
        do {
            digits[0]++;
            rest -= 1000;
        } while (rest >= 1000);
    }
    while (rest >= 100) {
        digits[1]++;
        rest -= 100;
    }
    while (rest >= 10) {
        digits[2]++;
        rest -= 10;
    }
    digits[3] = rest;
    if (value >= 1000) {
        return 0;
    }
    if (value >= 100) {
        return 1;
    }
    small = value < 10;
    three = 3;
    if (small) {
        return three;
    }
    return 2;
}

/* a number with the menu's digit sprites */
void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 arg3) {
    MenuNumber number;

    number.value = value;
    number.digits = arg3;
    number.padding = arg2;
    number.pri = pri;
    number.color = 0;
    number.wide = 0;
    if (sprite->tanim != gMenuNumberAnim) {
        number.wide = 1;
    }
    number.suffix = 0;
    MenuDrawNumberEx(sprite, &number);
}

/* draws a number at the sprite's position, moving it past the digits */
void MenuDrawNumberEx(NJS_SPRITE *sprite, MenuNumber *number) {
    u8 digits[16];
    NJS_SPRITE copy;
    NJS_TEXANIM thin;
    NJS_TEXANIM wide;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
    s32 i;
    s32 length;
    u8 *d;

    tlist = sprite->tlist;
    tanim = sprite->tanim;
    thin = gMenuNumberThinAnim;
    wide = gMenuNumberWideAnim;
    sprite->tlist = &gMsgTexList;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            sprite->tanim = &thin;
        } else {
            sprite->tanim = &wide;
        }
        switch ((u32)number->color) {
        case 0:
            break;
        case 1:
            sprite->tanim->v1 += 0x30;
            sprite->tanim->v2 += 0x30;
            break;
        case 2:
            sprite->tanim->v1 += 0x60;
            sprite->tanim->v2 += 0x60;
            break;
        case 3:
            sprite->tanim->v1 += 0x90;
            sprite->tanim->v2 += 0x90;
            break;
        case 4:
            sprite->tanim->v1 += 0xC0;
            sprite->tanim->v2 += 0xC0;
            break;
        }
    }
    if (number->suffix == 3) {
        sprite->tanim = &wide;
        sprite->tanim->u1 = 0xB4;
        sprite->tanim->u2 = 0xC0;
        sprite->p.y += 8.0f;
        DrawSprite2D(sprite, 0, number->pri, 0x22);
        sprite->p.x += 12.0f;
        sprite->p.y -= 8.0f;
    }
    if (number->wide == 0) {
        sprite->tanim = &thin;
    } else {
        sprite->tanim = &wide;
    }
    d = digits;
    switch (number->padding) {
    case 0:
        length = FldIntToDigits(number->value, d, number->digits);
        break;
    case 1:
    case 2:
        length = FldIntToDigitsN(number->value, d, number->digits);
        break;
    }
    i = number->digits - length;
    if (number->padding == 2) {
        s32 n;

        if (i > 0) {
            n = i;
            do {
                DrawSprite2D(sprite, 0, number->pri, 0x22);
                sprite->p.x += 12.0f;
            } while (--n != 0);
        }
    } else {
        sprite->p.x += i * 12.0f;
    }
    for (; i < number->digits; i++, d++) {
        sprite->tanim->u1 = *d * 12;
        sprite->tanim->u2 = *d * 12 + 12;
        if (number->wide == 2) {
            copy.p.x = sprite->p.x;
            copy.p.y = sprite->p.y;
            copy.tlist = &gMenuTexList;
            copy.tanim = gMenuNumberAnim;
            copy.ang = 0;
            copy.sx = 1.0f;
            copy.sy = 1.0f;
            copy.p.z = 0.0f;
            DrawSprite2D(&copy, *d, number->pri, 0x22);
        } else {
            DrawSprite2D(sprite, 0, number->pri, 0x22);
        }
        sprite->p.x += 12.0f;
    }
    if (number->suffix == 1) {
        sprite->tanim->u1 = 0x78;
        sprite->tanim->u2 = 0x84;
        DrawSprite2D(sprite, 0, number->pri, 0x22);
        sprite->p.x += 12.0f;
    } else if (number->suffix == 2) {
        sprite->tanim->u1 = 0x84;
        sprite->tanim->u2 = 0x90;
        DrawSprite2D(sprite, 0, number->pri, 0x22);
        sprite->p.x += 12.0f;
    }
    sprite->tlist = tlist;
    sprite->tanim = tanim;
}

/* fill n words */
void MemFillWords(s32 *p, s32 n, s32 value) {
    for (; n > 0; n--) {
        *p++ = value;
    }
}

/* hue in BAMS units to a light colour */
Color ColorFromHue(s32 unused, Color color, f32 hue) {
    s32 t;
    s32 again;

    color.a = 0xFF;
    if (hue < 65536.0f / 3.0f) {
        t = hue / (65536.0f / 3.0f) * 128.0f;
        color.r = 0xFF;
        color.g = t + 0x7F;
        color.b = ~t;
    } else if (hue < 65536.0f * 2.0f / 3.0f) {
        t = (hue - 65536.0f / 3.0f) / (65536.0f / 3.0f) * 128.0f;
        color.r = ~t;
        color.g = 0xFF;
        color.b = t + 0x7F;
    } else {
        t = again = (hue - 65536.0f * 2.0f / 3.0f) / (65536.0f / 3.0f) * 128.0f;
        color.r = t + 0x7F;
        color.g = ~again;
        color.b = 0xFF;
    }
    return color;
}

/* how long since the field was started */
void PlayTimeSessionSeconds(void) {
    Clock now;
    s32 end;
    s32 start;

    (*(void (**)(Clock *))syRtcGetDateSlot)(&now);
    syRtcDateToCount(&now, &end);
    syRtcDateToCount(&gFieldStartDate, &start);
    gPlayTimeSessionSeconds = end - start;
}

/* marks the four windows unused */
static inline void ClearWindows(void) {
    MenuWindow *window = gMenuWindowSlots;
    s32 i;

    for (i = 0; i < 4; i++, window++) {
        window->state = 0;
    }
}

/* loads the menu's data file, one step a call; returns 1 when it is all there */
s32 MenuLoadResourcePack(void) {
    switch (gMenuPackStep) {
    case 1: {
        gMenuPackRead = FieldReadStart(0xA1, 0xB, FieldHeapAlloc);
        gMenuPackStep++;
        break;
    }
    case 2: {
        s32 read = gMenuPackRead;
        s32 sectors;
        void *data;

        if (FieldReadState(read) != 2) {
            break;
        }
        sectors = FieldReadSectors(read);
        data = FieldReadData(read);
        mMemCopy32(gMenuPackData, data, (sectors << 11) >> 5);
        FieldHeapFree(data);
        FieldReadFree(read);
        gMenuPackChunks = (ChunkList *)gFieldWorkBuffer;
        FileChunkParse(gMenuPackData, sectors, gFieldWorkBuffer);
        {
            ChunkList *list = gMenuPackChunks;

            if (list->count > 0) {
                s32 count = list->count;
                u32 *entry = (u32 *)list + 2;
                u8 *found = gMenuPackModelChunk;

                do {
                    if (entry[-1] == 0x4D434A4E) {
                        found = (u8 *)entry[0];
                    }
                    entry += 3;
                } while (--count != 0);
                gMenuPackModelChunk = found;
            }
        }
        gMenuPackStep++;
        break;
    }
    case 3: {
        MenuMemberPanelsShow(1);
        MenuMemberPanelSetState(4, 0x10, 1);
        ClearWindows();
        gMenuPackStep++;
        break;
    }
    case 0:
    case 4:
        gMenuPackStep++;
        break;
    }
    if (gMenuPackStep == 5) {
        gMenuPackStep = 0;
        return 1;
    }
    return 0;
}
