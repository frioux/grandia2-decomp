/* The renderer: binding a texture, uploading it first if need be.
 *
 * What the match depends on:
 *  - thTexRowsByteSize takes the number of rows too: min(left, rows) stays in
 *    its argument register. That moved `y += rows`, `qwc -= len` before the send.
 *  - Register qwords store the address first, then the value; the upload's GIF
 *    tag stores the value first.
 *  - `flush = 1` comes before the test of `flags & 4` (it fills the delay slot).
 *  - TEX0's high word ends in `csa << 24` with csa just set to 0: combine folds
 *    it away last, which groups the other terms as on the disc. Likewise
 *    `(th & 3) << 30` last in the low word.
 *  - csa = 0 stands in both branches that recognise a paletted format. Set in
 *    one place it is moved next to its use and takes another register.
 */
/* The renderer: making a texture the one the GS draws with. */
#include "th_render.h"

typedef struct {
    u32 id;
    u8 unk4[0x14];
    u16 gbix;
    u16 format; /* the high byte is the PVR category */
    s32 type;
    u8 unk20[0x14];
    s32 loaded; /* its address in GS memory, 0 if it has to be uploaded */
} Tex;

typedef struct {
    u32 id;
    void *data;
    s32 size;
} ThTexBuffer;

extern u32 thTexBoundId;
extern u32 thTexBoundClut;
extern s32 thTexWorkGsAddr;
extern s32 njTexClamp;
extern s32 njTexShadingMode;
extern s32 thTexTypeToPsm(s32);
extern ThTexBuffer *thTexBufferFind(u32);
extern s32 thTexWidth(void *);
extern s32 thTexHeight(void *);
extern u32 thTexRowsByteSize(Tex *, s32);
extern void vifDirectSend(ThQword *, s32);
extern void vifDirectBegin(void);
extern void vifDirectSetCount(s32);
extern void vifDirectEnd(void);
extern void vifCloseDmaTag(void);
extern void vifAddRefTag(void *, s32);
extern void vifAddCntTag(void);
extern s32 thTex_Get_ClutPt(s32, s32);
extern void thPaletteUpload(s32, s32);
extern void th_alphablend(ThQword *);

/* write one quadword of the packet; PUTR stores the address first */
#define PUT(V, A)        \
    pkt[n].d[0] = (V);   \
    pkt[n].d[1] = (A);   \
    n++
#define PUTR(V, A)       \
    pkt[n].d[1] = (A);   \
    pkt[n].d[0] = (V);   \
    n++

/* Put a texture's registers in pkt and send it, first uploading the texture if
 * it is not in GS memory. flags: 1 always modulate (TFX 0),
 * 2 bilinear filter, 4 only upload. Returns 0 if there is no such texture. */
s32 thTexBind(Tex *t, ThQword *pkt, s32 *pos, u32 clut, s32 flags) {
    ThTexBuffer *img;
    s32 n;
    s32 tw;
    s32 th;
    s32 psm;
    s32 dbw;
    s32 dbp;
    s32 csa;
    s32 tfx;
    s32 clutBits;
    s32 w;
    s32 h;
    s32 i;
    s32 flush = 0;
    s32 paletted;
    s32 nloop;
    s32 mag;
    s32 min;
    s32 wms;
    s32 wmt;

    n = *pos;
    psm = thTexTypeToPsm(t->type);
    tfx = 0;
    clutBits = 0;
    if (t->loaded == 0) {
        img = thTexBufferFind(t->id);
        if (img == 0) {
            return 0;
        }
    }
    if (thTexBoundId == t->id) {
        if (clut != -1) {
            if (thTexBoundClut != clut) {
                thTexBoundClut = clut;
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        thTexBoundId = t->id;
        thTexBoundClut = clut;
    }
    w = thTexWidth(&t->gbix);
    h = thTexHeight(&t->gbix);
    for (tw = 0, i = 1; i < w; i *= 2) {
        tw++;
    }
    for (th = 0, i = 1; i < h; i *= 2) {
        th++;
    }
    dbw = (w + 63) >> 6;
    dbp = t->loaded & 0x3FFF;
    if (t->loaded == 0) {
        s32 qwc = (img->size + 15) >> 4;
        s32 y = 0;
        s32 rows = h / ((qwc + 0x7FFE) / 0x7FFF);
        u8 *data = img->data;
        s32 left = h;

        dbp = thTexWorkGsAddr;
        while (qwc > 0) {
            s32 len;

            PUT(0x1000000000000004, 0xE);
            PUTR(((u64)dbw << 16) | ((u64)psm << 24) | ((u64)(u32)dbp << 32) | ((u64)dbw << 48) | ((u64)psm << 56), 0x50);
            PUTR(((u64)y << 16) | ((u64)y << 48), 0x51);
            PUTR((u64)w | ((u64)(u32)(left < rows ? left : rows) << 32), 0x52);
            PUTR(0, 0x53);
            len = (thTexRowsByteSize(t, left < rows ? left : rows) + 15) >> 4;
            y += rows;
            pkt[n].d[0] = (len | 0x8000) | ((u64)0x8000 << 44);
            pkt[n].d[1] = 0;
            qwc -= len;
            vifDirectSend(pkt, n + 1);
            n = 0;
            vifDirectBegin();
            left -= rows;
            vifDirectSetCount(len);
            vifDirectEnd();
            vifCloseDmaTag();
            vifAddRefTag(data, len);
            vifAddCntTag();
            data += len * 16;
        }
        flush = 1;
        if (flags & 4) {
            return;
        }
    }
    paletted = 0;
    if ((t->format & 0x7F00) == 0x500 || (t->format & 0x7F00) == 0x600) {
        psm = 0x14;
        paletted = 1;
        csa = 0;
    } else if ((t->format & 0x7F00) == 0x700 || (t->format & 0x7F00) == 0x800) {
        psm = 0x13;
        paletted = 1;
        csa = 0;
    }
    if (paletted) {
        s32 cbp;

        if (clut == -1) {
            clut = 0;
        }
        flush = 1;
        cbp = thTex_Get_ClutPt(psm, clut);
        thPaletteUpload(psm, clut);
        clutBits = (cbp << 5) | ((csa << 24) | (1 << 29));
    }
    nloop = 7;
    if (!flush) {
        nloop = 6;
    }
    PUTR((nloop | 0x8000) | ((u64)0x8000 << 45), 0xE);
    if (flush) {
        PUTR(0, 0x3F);
    }
    th_alphablend(&pkt[n++]);
    if (njTexShadingMode == 3 || njTexShadingMode == 1) {
        tfx = 1;
    } else if (njTexShadingMode == 0 || njTexShadingMode == 2) {
        tfx = 0;
    }
    csa = 0;
    if (flags & 1) {
        tfx = 0;
    }
    pkt[n].d[1] = 6;
    pkt[n].w[1] = ((th >> 2) & 3) | (1 << 2) | (tfx << 3) | clutBits | (csa << 24);
    pkt[n].w[0] = dbp | ((dbw & 0x3F) << 14) | ((psm & 0x3F) << 20) | ((tw & 0xF) << 26) | ((th & 3) << 30);
    n++;
    if (flags & 2) {
        min = 1;
        mag = 1;
    } else {
        min = 0;
        mag = 0;
    }
    pkt[n].w[0] = 1 | (mag << 5) | (min << 6);
    pkt[n].d[1] = 0x14;
    pkt[n].w[1] = 0;
    n++;
    pkt[n].d[1] = 0x3B;
    pkt[n].w[1] = 0x80;
    pkt[n].w[0] = 0;
    n++;
    PUTR(0, 0x49);
    if (njTexClamp == 3) {
        wms = 1;
        wmt = 1;
    } else if (njTexClamp == 2) {
        wms = 1;
        wmt = 0;
    } else if (njTexClamp == 1) {
        wms = 0;
        wmt = 1;
    } else {
        wms = 0;
        wmt = 0;
    }
    pkt[n].w[0] = wms | (wmt << 2);
    pkt[n].w[1] = 0;
    pkt[n].d[1] = 8;
    vifDirectSend(pkt, n + 1);
    *pos = 0;
    return 1;
}
