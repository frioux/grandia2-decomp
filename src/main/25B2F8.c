#include "common.h"

extern void thMtxFromQuat(u8 *, s32);
extern s32 njMultiMatrix(s32, u8 *);

void njQuaternion(s32 a) {
    u8 buffer[64];

    thMtxFromQuat(buffer, a);
    njMultiMatrix(0, buffer);
}

/* G: 8 */

typedef struct  {
    s32 unk0;
    u32 count;
} TexList;
typedef struct  {
    u8 pad0[0x18];
    u8 pad18[2];
    u16 format;
    s32 group;
    u8 pad20[4];
    u32 unk24;
    u32 unk28;
    u32 unk2C;
} Tex;
typedef struct  {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 source_x;
    s32 source_y;
    s32 width;
} Rect;
extern TexList *njCurrentTexList[];
extern Tex *thTexListGetNum(u32);
extern u8 *thTex_Get_Image(Tex *);
extern s32 thTexTypeToPsm(s32);
extern s32 thTexWidth(void *);
extern void thTex_Load_Conv(Tex *, u8 *, u32, u8 *, Rect *);
extern void thTexLoadImage(Tex *, u8 *);
extern void scePrintf(char *, ...);
extern char D_003FCBE8[];

s32 njReLoadRectangleTexturePartNum(u32 number, u8 *data, s32 unused, Rect *rect) {
    Tex *tex;
    u8 *image;
    s32 kind;
    s32 stride;
    s32 line;
    s32 from;
    s32 to;
    u16 format;
    u32 saved24;
    u32 saved28;
    u32 saved2C;
    if ((!njCurrentTexList[0]) || (number >= njCurrentTexList[0]->count)) {
        return -1;
    }
    tex = thTexListGetNum(number);
    image = thTex_Get_Image(tex);
    if (rect->x || rect->y || rect->source_x || rect->source_y) {
        format = tex->format;
        kind = thTexTypeToPsm(tex->group);
        stride = thTexWidth(&tex->pad18);
        line = stride;
        if (rect->width) {
            line = rect->width;
        }
        switch (format & 0x7F00) {
            case 0x100:
            case 0x300:
            case 0x900:
            case 0xD00:
            case 0x1000:
                to = (rect->y * stride) + rect->x;
                from = (rect->source_y * line) + rect->source_x;
                if (!rect->width) {
                    from = 0;
                }
                if (!kind) {
                    from <<= 2;
                    to <<= 2;
                } else {
                    from <<= 1;
                    to <<= 1;
                }
                break;
            default:
                scePrintf(D_003FCBE8, format);
                for (;;) {
                }
        }
    } else {
        to = 0;
        from = 0;
    }
    saved24 = tex->unk24;
    saved28 = tex->unk28;
    saved2C = tex->unk2C;
    thTex_Load_Conv(tex, data + from, (rect->width << 16) | (from & 0xFFFF), image + to, rect);
    tex->unk24 = saved24;
    tex->unk28 = saved28;
    tex->unk2C = saved2C;
    thTexLoadImage(tex, image);
    return 1;
}
