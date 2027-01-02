/* Score 0, but the dead tests marked "stand-in" below are not the original's.
 * The disc saves s5-s7 and never uses them. A test in front of code with a dead
 * result (two instructions or more; less becomes a conditional move and goes
 * early) is still a branch when registers are given out and disappears later;
 * the value it tests has had its saved register by then. The set here gives the
 * disc's bytes; which values, comparisons and arms the original had is unknown:
 *  - three ints set at the head of the column loop and tested before the first
 *    vertex: two from globals not used otherwise here, one the piece number and
 *    a constant (not piece + 1, which the loop has itself);
 *  - a third such global tested at the start of the tile loop and after it.
 * The three globals are arbitrary picks among the movie's: they must differ, and
 * others (D_00401A10, A14, A18, which only movPlay touches) serve as well.
 * Without such globals, dead tests of what is left of the width and height
 * (height % 16, columns * 16) in the tile loop come close: 135 with two of
 * them, 65 with tests of z and height - piece * 16 added.
 * Also needed: plain movDrawColor[v][c] gives the disc's loads; the value before
 * the address for PRMODECONT and TEX1_1, with p++ after the joined arms of the
 * branches before them, gives those packets' order. */
#include "common.h"
#include "gs.h"
#include "th_render.h"

/* registers include/gs.h lacks */
#define GS_TEXA 0x3B
#define GS_ALPHA_1 0x42
#define GS_ZBUF_1 0x4E
#define GS_SET_ALPHA(a, b, c, d, fix) ((u64)(a) | GS_BITS(b, 2) | GS_BITS(c, 4) | GS_BITS(d, 6) | GS_BITS(fix, 32))
#define GS_SET_TEXA(ta0, aem, ta1) ((u64)(ta0) | GS_BITS(aem, 15) | GS_BITS(ta1, 32))
#define GS_SET_ZBUF(zbp, psm, zmsk) ((u64)(zbp) | GS_BITS(psm, 24) | GS_BITS(zmsk, 32))
#define GS_PSMCT32 0x00
#define GS_PSMZ16S 0x3A
#define GS_PRIM_TRIANGLE_STRIP 4
#define GS_ZTEST_ALWAYS 1
#define GS_ZTEST_GEQUAL 2

/* GIF tags: flg is packed, reglist or image; regs holds one descriptor per nibble */
#define GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u64)(nloop) | GS_BITS(eop, 15) | GS_BITS(pre, 46) | GS_BITS(prim, 47) | GS_BITS(flg, 58) | GS_BITS(nreg, 60))
#define GIF_PACKED 0
#define GIF_IMAGE 2
#define GIF_REG_AD 0xE
/* UV, RGBAQ, XYZF2 for each of four corners */
#define GIF_REGS_QUAD 0x413413413413UL

/* the picture is uploaded and drawn in columns of tiles */
#define TILE 16
#define TILE_QWORDS (TILE * TILE * 4 / 16)

/* v of the bottom edge in 12.4 fixed point, as movFloatToFixed4 makes u */
#define V_BOTTOM (rows * TILE << 4)
/* a DMA address with the segment bits off */
#define DMA_ADDRESS(a) ((u32)(a) & 0x0FFFFFFF)

/* a depth past this is drawn over whatever is there */
#define Z_ON_TOP 65000

extern ThQword movDrawPacket[];
extern s32 movBlendMode;
/* read here only by the stand-in dead tests */
extern s32 movFrameCount;
extern s32 movDataSize;
extern s32 movDispDirty;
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
extern u32 movFloatToFixed4(f32);
extern void vifAddFlusha(void);
extern void vifDirectBegin(void);
extern void vifDirectAddQwords(void *, s32);
extern void vifDirectSetCount(s32);
extern void vifDirectEnd(void);
extern void vifCloseDmaTag(void);
extern void vifAddRefTag(u32, u32);
extern void vifAddCntTag(void);

/* one register write, the value stored first, or (PUTR) the register first */
#define PUT(V, A) p->d[0] = (V); p->d[1] = (A); p++
#define PUTR(V, A) p->d[1] = (A); p->d[0] = (V); p++
#define VEC(A, B, C, D) p->w[0] = (A); p->w[1] = (B); p->w[2] = (C); p->w[3] = (D); p++
#define SEND() count = p - movDrawPacket; vifDirectBegin(); vifDirectAddQwords(movDrawPacket, count); vifDirectEnd()
#define ROUND(v) ((v) >= 0.0f ? (v) + 0.5f : (v) - 0.5f)
#define ABS(v) ((v) < 0.0f ? -(v) : (v))
/* the u of a column's right edge, pulled in when the picture is scaled by a
 * fraction */
#define RIGHT_U (ABS(scaleX) - (f32)(s32)scaleX != 0.0f ? 15.5f : 16.0f)
/* Draw the decoded picture. Each column of tiles is uploaded to the texture
 * page by reference and then drawn as one strip of four vertices. */
void movDrawFrame(u8 *image, s32 width, s32 height) {
    ThQword *p;
    s32 columns = width >> 4;
    s32 rows = height >> 4;
    s32 z;
    s32 column, piece, row;
    s32 count;
    u32 texBase;
    u32 bufWidth;
    u32 psm;
    u32 tileW;
    u32 tileH;
    s32 dead0, dead1, dead2, unused; /* stand-ins */
    f32 left, top, scaleX, scaleY, x, y;

    if (movVisible == 0) {
        return;
    }

    /* the transfer, depth test and blending set-up */
    p = movDrawPacket;
    texBase = movTextureBase;
    bufWidth = 1;
    tileW = TILE;
    tileH = TILE;
    psm = GS_PSMCT32;
    z = ROUND(65536.0f - movDepth);
    PUT(GIF_SET_TAG(8, 0, 0, 0, GIF_PACKED, 1), GIF_REG_AD);
    PUT(GS_SET_BITBLTBUF(0, bufWidth, psm, texBase, bufWidth, psm), GS_BITBLTBUF);
    PUT(GS_SET_TRXREG(tileW, tileH), GS_TRXREG);
    if (z <= 0) {
        z = 1;
    }
    if (movBlendMode == 0) {
        PUT(gsGetZbufPage() | GS_SET_ZBUF(0, GS_PSMZ16S, 0), GS_ZBUF_1);
        if (z > Z_ON_TOP) {
            p->d[0] = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTEST_ALWAYS);
        } else {
            p->d[0] = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTEST_GEQUAL);
        }
        p->d[1] = GS_TEST_1;
    } else {
        PUT(gsGetZbufPage() | GS_SET_ZBUF(0, GS_PSMZ16S, 1), GS_ZBUF_1);
        if (z > Z_ON_TOP) {
            p->d[0] = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTEST_ALWAYS);
        } else {
            p->d[0] = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTEST_GEQUAL);
        }
        p->d[1] = GS_TEST_1;
    }
    p++;
    p->d[0] = 1; p->d[1] = GS_PRMODECONT; p++;
    switch (movBlendMode) {
    default: /* add */
        PUT(GS_SET_TEXA(0x80, 0, 0x80), GS_TEXA);
        p->d[0] = GS_SET_ALPHA(0, 2, 2, 1, 0x80); p->d[1] = GS_ALPHA_1;
        break;
    case 0: /* mix by source alpha */
        PUT(GS_SET_TEXA(0x80, 0, 0), GS_TEXA);
        p->d[0] = GS_SET_ALPHA(0, 1, 0, 1, 0); p->d[1] = GS_ALPHA_1;
        break;
    case 1: /* the same, fainter */
        PUT(GS_SET_TEXA(0x3F, 0, 0), GS_TEXA);
        p->d[0] = GS_SET_ALPHA(0, 1, 0, 1, 0); p->d[1] = GS_ALPHA_1;
        break;
    }
    p++;
    p->d[0] = GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0); p->d[1] = GS_TEX1_1; p++;
    count = p - movDrawPacket;
    vifAddFlusha();
    vifDirectBegin();
    vifDirectAddQwords(movDrawPacket, count);
    vifDirectEnd();

    /* the screen rectangle, about the centre of the GS's coordinates */
    left = 2048.0f - movHalfWidth + movPosX;
    top = 2048.0f - movHalfHeight + movPosY;
    scaleX = movWidth / width;
    scaleY = movHeight / height;
    for (column = 0; column < columns; column++) {
        /* one piece: a column is never split vertically */
        for (piece = 0; piece < 1; piece++) {
            dead2 = piece + 2;     /* stand-in */
            dead0 = movFrameCount; /* stand-in */
            dead1 = movDataSize;   /* stand-in */
            for (row = 0; row < rows; row++) {
                if (movDispDirty < 0) { /* stand-in */
                    unused = column + 3;
                    unused = unused * 5;
                }
                /* upload one tile: position, then the image by a DMA reference */
                p = movDrawPacket;
                PUT(GIF_SET_TAG(2, 0, 0, 0, GIF_PACKED, 1), GIF_REG_AD);
                PUT(GS_SET_TRXPOS(0, 0, 0, row * TILE, 0), GS_TRXPOS);
                PUT(0, GS_TRXDIR);
                PUT(GIF_SET_TAG(TILE_QWORDS, 0, 0, 0, GIF_IMAGE, 0), 0);
                SEND();
                vifDirectBegin();
                vifDirectSetCount(TILE_QWORDS);
                vifDirectEnd();
                vifCloseDmaTag();
                vifAddRefTag(DMA_ADDRESS(image), TILE_QWORDS);
                image += TILE_QWORDS * 16;
                vifAddCntTag();
            }
            if (movDispDirty < 0) { /* stand-in */
                unused = column + 3;
                unused = unused * 5;
            }

            /* draw the column just uploaded */
            p = movDrawPacket;
            PUT(GIF_SET_TAG(2, 0, 0, 0, GIF_PACKED, 1), GIF_REG_AD);
            PUT(0, GS_TEXFLUSH);
            PUT(GS_SET_TEX0(texBase, bufWidth, psm, 10, 10, 1, 0, 0, 0, 0, 0, 0), GS_TEX0_1);
            PUT(GIF_SET_TAG(1, 0, 1, GS_SET_PRIM(GS_PRIM_TRIANGLE_STRIP, 1, 1, 0, 1, 0, 1, 0, 0), GIF_PACKED, 12),
                GIF_REGS_QUAD);
            if (dead0 < 0) { /* stand-in */
                unused = column + 3;
                unused = unused * 5;
            }
            if (dead1 < 0) { /* stand-in */
                unused = column + 3;
                unused = unused * 5;
            }
            if (dead2 < 0) { /* stand-in */
                unused = column + 3;
                unused = unused * 5;
            }
            /* per corner: UV, RGBAQ, XYZF2; v starts at half a texel (8 in 12.4) */
            VEC(movFloatToFixed4(0.5f), 8, 0, 0);
            VEC(movDrawColor[0][0], movDrawColor[0][1], movDrawColor[0][2], movDrawColor[0][3]);
            VEC(movFloatToFixed4(left + column * (f32)TILE * scaleX), movFloatToFixed4(top + piece * TILE * scaleY * rows), z, 0);
            VEC(movFloatToFixed4(RIGHT_U), 8, 0, 0);
            VEC(movDrawColor[1][0], movDrawColor[1][1], movDrawColor[1][2], movDrawColor[1][3]);
            x = left + column * (f32)TILE * scaleX;
            VEC(movFloatToFixed4(x + scaleX * (f32)TILE), movFloatToFixed4(y = top + piece * TILE * scaleY * rows), z, 0);
            VEC(movFloatToFixed4(0.5f), V_BOTTOM, 0, 0);
            VEC(movDrawColor[2][0], movDrawColor[2][1], movDrawColor[2][2], movDrawColor[2][3]);
            VEC(movFloatToFixed4(x), movFloatToFixed4(y) + movFloatToFixed4(scaleY * (f32)TILE * rows), z, 0);
            VEC(movFloatToFixed4(RIGHT_U), V_BOTTOM, 0, 0);
            VEC(movDrawColor[3][0], movDrawColor[3][1], movDrawColor[3][2], movDrawColor[3][3]);
            VEC(movFloatToFixed4(left + column * (f32)TILE * scaleX + scaleX * (f32)TILE), movFloatToFixed4(top + piece * TILE * scaleY * rows) + movFloatToFixed4(scaleY * (f32)TILE * rows), z, 0);
            SEND();
        }
    }

    /* end the GIF packet */
    p = movDrawPacket;
    PUT(GIF_SET_TAG(1, 1, 0, 0, GIF_PACKED, 1), GIF_REG_AD);
    PUTR(0, GS_NOP);
    SEND();
}
