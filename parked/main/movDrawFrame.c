/* score 1630: same frame, saved registers and size (2444) as the disc; left are
 * registers, the loads of movDrawColor (the disc takes them all, after the first,
 * from one base register) and the head of the column loop.
 * What closes most of the gap: pointers to movDrawColor and its rows next to
 * direct indexing. Their pseudos add the pressure that spills j+1 and keeps the
 * packet buffer's address out of a register. The disc saves s5-s7 without using
 * them, so there the pointers' loads were presumably folded into the base
 * register; no form found does that.
 * Ruled out: inline SEND/VEC/colour/PUT helpers, block-local n, cursor-style
 * PUT/VEC, other j loops, cc 991111, nosched, G: 8, row pointers declared in one
 * place. Permuter results below 1170 with rows read through these pointers
 * changed behaviour (a lost p++, colour read before it was set): check any. */
#include "common.h"

typedef union {
    struct {
        u64 value;
        u64 address;
    } reg;
    s32 w[4];
} Qword;
extern Qword movDrawPacket[];
extern s32 movBlendMode;
extern s32 movVisible;
extern f32 movDepth;
extern u32 movTextureBase;
extern s32 movHalfWidth;
extern s32 movHalfHeight;
extern f32 movPosX;
extern f32 movPosY;
extern f32 movWidth;
extern f32 movHeight;
extern s32 movDrawColor[4][4];
extern u64 gsGetZbufPage(void);
extern s32 movFloatToFixed4(f32);
extern void vifAddFlusha(void);
extern void vifDirectBegin(void);
extern void vifDirectAddQwords(Qword *, s32);
extern void vifDirectSetCount(s32);
extern void vifDirectEnd(void);
extern void vifCloseDmaTag(void);
extern void vifAddRefTag(u32, s32);
extern void vifAddCntTag(void);

#define PUT(V, A) p->reg.value = (V); p->reg.address = (A); p++
#define PUTR(V, A) p->reg.address = (A); p->reg.value = (V); p++
#define VEC(A, B, C, D) p->w[0] = (A); p->w[1] = (B); p->w[2] = (C); p->w[3] = (D); p++
#define SEND() n = p - movDrawPacket; vifDirectBegin(); vifDirectAddQwords(movDrawPacket, n); vifDirectEnd()
#define ROUND(v) ((v) >= 0.0f ? (v) + 0.5f : (v) - 0.5f)
#define ABS(v) ((v) < 0.0f ? -(v) : (v))
#define EDGE (ABS(sx) - (f32)(s32)sx != 0.0f ? 15.5f : 16.0f)

/* Upload the decoded picture in columns of 16 pixels and draw each as a sprite. */
void movDrawFrame(u8 *image, s32 width, s32 height) {
    Qword *p;
    s32 (*color)[4];
    s32 *row0;
    s32 *row1;
    s32 *row2;
    s32 *row3;
    s32 columns = width >> 4;
    s32 rows = height >> 4;
    s32 z;
    s32 i, j, k;
    s32 n;
    u64 tex1;
    u32 base;
    u32 bw;
    u32 psm;
    u32 w;
    u32 h;
    f32 left, top, sx, sy, x, y;

    if (movVisible == 0) {
        return;
    }
    p = movDrawPacket;
    base = movTextureBase;
    bw = 1;
    w = 16;
    h = 16;
    psm = 0;
    z = ROUND(65536.0f - movDepth);
    PUT(8 | (1UL << 60), 0xE);
    PUT(((u64)bw << 16) | ((u64)psm << 24) | ((u64)base << 32) | ((u64)bw << 48) | ((u64)psm << 56), 0x50);
    PUT((u64)w | ((u64)h << 32), 0x52);
    if (z <= 0) {
        z = 1;
    }
    if (movBlendMode == 0) {
        PUT(gsGetZbufPage() | 0x3A000000 , 0x4E);
        if (z > 65000) {
            p->reg.value = 0x30000;
        } else {
            p->reg.value = 0x50000;
        }
        p->reg.address = 0x47;
        p++;
    } else {
        PUT(gsGetZbufPage() | (0x9D00UL << 17), 0x4E);
        if (z > 65000) {
            p->reg.value = 0x30000;
        } else {
            p->reg.value = 0x50000;
        }
        p->reg.address = 0x47;
        p++;
    }
    tex1 = 0x60;
    PUT(1, 0x1A);
    switch (movBlendMode) {
    default:
        PUT((0x80UL << 32) | 0x80, 0x3B);
        PUT((0x80UL << 32) | 0x68, 0x42);
        break;
    case 0:
        PUT(0x80, 0x3B);
        PUT(0x44, 0x42);
        break;
    case 1:
        PUT(0x3F, 0x3B);
        PUT(0x44, 0x42);
        break;
    }
    PUT(tex1, 0x14);
    n = p - movDrawPacket;
    vifAddFlusha();
    vifDirectBegin();
    vifDirectAddQwords(movDrawPacket, n);
    vifDirectEnd();
    left = 2048.0f - movHalfWidth + movPosX;
    top = 2048.0f - movHalfHeight + movPosY;
    sx = movWidth / width;
    sy = movHeight / height;
    for (i = 0; i < columns; i++) {
        for (j = 0; j < 1; j++) {
            for (k = 0; k < rows; k++) {
                p = movDrawPacket;
                PUT(2 | (1UL << 60), 0xE);
                PUT((u64)(k * 16) << 48, 0x51);
                PUT(0, 0x53);
                PUT((0x8000000UL << 32) | 0x40, 0);
                SEND();
                vifDirectBegin();
                vifDirectSetCount(0x40);
                vifDirectEnd();
                vifCloseDmaTag();
                vifAddRefTag((u32)image & 0x0FFFFFFF, 0x40);
                image += 0x400;
                vifAddCntTag();
            }
            color = movDrawColor;
            p = movDrawPacket;
            PUT(2 | (1UL << 60), 0xE);
            PUT(0, 0x3F);
            PUT((u64)base | ((u64)bw << 14) | ((u64)psm << 20) | (10UL << 26) | (10UL << 30) | (1UL << 34), 6);
            PUT((0xC0AE4000UL << 32) | 1, 0x413413413413UL);
            VEC(movFloatToFixed4(0.5f), 8, 0, 0);
            row1 = color[1];
            row0 = color[0];
            VEC(movDrawColor[0][0], row0[1], color[0][2], color[0][3]);
            row2 = color[2];
            VEC(movFloatToFixed4(left + i * 16.0f * sx), movFloatToFixed4(top + j * 16 * sy * rows), z, 0);
            VEC(movFloatToFixed4(EDGE), 8, 0, 0);
            VEC(color[1][0], color[1][1], row1[2], movDrawColor[1][3]);
            x = left + i * 16.0f * sx;
            VEC(movFloatToFixed4(x + sx * 16.0f), movFloatToFixed4(y = top + j * 16 * sy * rows), z, 0);
            VEC(movFloatToFixed4(0.5f), rows << 8, 0, 0);
            VEC(movDrawColor[2][0], movDrawColor[2][1], row2[2], movDrawColor[2][3]);
            row3 = color[3];
            VEC(movFloatToFixed4(x), movFloatToFixed4(y) + movFloatToFixed4(sy * 16.0f * rows), z, 0);
            VEC(movFloatToFixed4(EDGE), rows << 8, 0, 0);
            VEC(color[3][0], movDrawColor[3][1], color[3][2], row3[3]);
            VEC(movFloatToFixed4(left + i * 16.0f * sx + sx * 16.0f), movFloatToFixed4(top + j * 16 * sy * rows) + movFloatToFixed4(sy * 16.0f * rows), z, 0);
            SEND();
        }
    }
    p = movDrawPacket;
    PUT(1 | 0x8000 | (1UL << 60), 0xE);
    PUTR(0, 0x7F);
    SEND();
}
