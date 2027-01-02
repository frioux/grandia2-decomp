/* score 2539 (1624 bytes, disc 1616); was 4271 (1628 bytes).
 *
 * Found:
 *  - thTexBoundClut is not volatile (volatile duplicates the `addiu` of &t->gbix
 *    into a branch delay slot).
 *  - The smaller of `left` and the rows is a u32-returning static inline; that
 *    gives the disc's slt/movz on a copy of `left`.
 *  - csa is a constant 0 that got no register (the disc reloads it and shifts
 *    it), so it is set where not every path reaches it. Setting it in the
 *    upload loop does that; the real place is unknown.
 *  - TEX0: reg first, then lo.w[0] as tbp|tbw|psm|tw|th, then the `flags & 1`
 *    test, then lo.w[1] with the 4 (tcc) or'ed last.
 * Left:
 *  - The disc computes `y += rows` and `qwc -= len` before vifDirectSend; here
 *    sched1 sinks them past it. A `do {} while (0)` around the send stops that
 *    but costs more elsewhere (score about 5000).
 *  - `return;` under `flags & 4` fills its delay slot with `ld ra`; the disc
 *    has `flush = 1` there.
 *  - One extra reload around the TEX0 words; stack slots of the flags&4, dbw
 *    and w temporaries are rotated; several spill reloads use other registers.
 * Ruled out: #pragma nosched (12000+); other spots for `y += rows`, a `for`
 * with it as the increment; u32 len/y/qwc; levers' further gains change
 * behaviour. The permuter reached 2443 only with a variable holding the shift
 * count 30 and `h` holding the 0x3F mask, at 1632 bytes; not kept.
 */
#include "common.h"

typedef struct  {
    u32 id;
    u8 pad4[0x14];
    u16 gbix;
    u16 format;
    s32 group;
    u8 pad20[0x14];
    s32 loaded;
} Tex;
typedef struct  {
    s32 unk0;
    void *data;
    s32 size;
} Image;
typedef struct  {
    union  {
        u64 d;
        u32 w[2];
    } lo;
    u64 reg;
} Qword;
extern u32 thTexBoundId;
extern s32 thTexWorkGsAddr;
extern u32 thTexBoundClut;
extern s32 njTexClamp;
extern s32 njTexShadingMode;
extern s32 thTexTypeToPsm();
extern Image *thTexBufferFind(u32);
extern s32 thTexWidth(void *);
extern s32 thTexHeight(void *);
extern u32 thTexRowsByteSize(Tex *);
extern void vifDirectSend(Qword *, s32);
extern void vifDirectBegin(void);
extern void vifDirectSetCount(s32);
extern void vifDirectEnd(void);
extern void vifCloseDmaTag(void);
extern void vifAddRefTag(void *, s32);
extern void vifAddCntTag(void);
extern s32 thTex_Get_ClutPt(s32, s32);
extern void thPaletteUpload(s32, s32);
extern void th_alphablend(Qword *);

static inline u32 imin(s32 a, s32 b) {
    if (a < b) return a;
    return b;
}
#define PUT(value, address) \
    pkt[n].lo.d = (value);   \
    pkt[n].reg = (address);  \
    n++

s32 thTexBind(Tex *t, Qword *pkt, s32 *pos, u32 clut, s32 flags) {
    Image *img;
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
    psm = thTexTypeToPsm(t->group);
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

            csa = 0;
            PUT(0x1000000000000004, 0xE);
            pkt[n].lo.d = ((u64)dbw << 16) | ((u64)psm << 24) | ((u64)(u32)dbp << 32) | ((u64)dbw << 48) | ((u64)psm << 56);
            pkt[n].reg = 0x50;
            n++;
            PUT(((u64)y << 16) | ((u64)y << 48), 0x51);
            PUT((u64)w | ((u64)imin(left, rows) << 32), 0x52);
            PUT(0, 0x53);
            len = (thTexRowsByteSize(t) + 15) >> 4;
            y += rows;
            pkt[n].lo.d = (len | 0x8000) | ((u64)0x8000 << 44);
            pkt[n].reg = 0;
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
        if (flags & 4) {
            return;
        }
        flush = 1;
    }
    paletted = 0;
    if ((t->format & 0x7F00) == 0x500 || (t->format & 0x7F00) == 0x600) {
        psm = 0x14;
        paletted = 1;
    } else if ((t->format & 0x7F00) == 0x700 || (t->format & 0x7F00) == 0x800) {
        psm = 0x13;
        paletted = 1;
    }
    if (paletted) {
        s32 cbp;

        if (clut == -1) {
            clut = 0;
        }
        flush = 1;
        cbp = thTex_Get_ClutPt(psm, clut);
        thPaletteUpload(psm, clut);
        clutBits = (cbp << 5) | ((csa << 24) | 0x20000000);
    }
    nloop = 7;
    if (!flush) nloop = 6;
    PUT((nloop | 0x8000) | ((u64)0x8000 << 45), 0xE);
    if (flush) {
        PUT(0, 0x3F);
    }
    th_alphablend(&pkt[n++]);
    if (njTexShadingMode == 3 || njTexShadingMode == 1) {
        tfx = 1;
    } else if (njTexShadingMode == 0 || njTexShadingMode == 2) {
        tfx = 0;
    }
    pkt[n].reg = 6;
    pkt[n].lo.w[0] = dbp | ((dbw & 0x3F) << 14) | ((psm & 0x3F) << 20) | ((tw & 0xF) << 26) | (th << 30);
    if (flags & 1) {
        tfx = 0;
    }
    pkt[n].lo.w[1] = ((th >> 2) & 3) | (tfx << 3) | clutBits | 4;
    n++;
    if (flags & 2) {
        min = 1;
        mag = 1;
    } else {
        min = 0;
        mag = 0;
    }
    pkt[n].lo.w[0] = 1 | (mag << 5) | (min << 6);
    pkt[n].lo.w[1] = 0;
    pkt[n].reg = 0x14;
    n++;
    pkt[n].reg = 0x3B;
    pkt[n].lo.w[1] = 0x80;
    pkt[n].lo.w[0] = 0;
    n++;
    pkt[n].reg = 0x49;
    pkt[n].lo.d = 0;
    n++;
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
    pkt[n].lo.w[0] = wms | (wmt << 2);
    pkt[n].lo.w[1] = 0;
    pkt[n].reg = 8;
    vifDirectSend(pkt, n + 1);
    *pos = 0;
    return 1;
}
