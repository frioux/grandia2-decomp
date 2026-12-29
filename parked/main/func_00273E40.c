/* score 6407: a real version, the structure is right; spill order and the first packet's register choices differ. */
#include "common.h"

typedef struct  {
    u32 id;
    u8 pad4[0x14];
    u16 gbix;
    u16 format;
    u8 pad1C[0x18];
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
extern u32 D_00DBCE54;
extern s32 D_00DBCE58;
extern volatile u32 D_002E8460;
extern s32 D_002E8468;
extern s32 D_002E8474;
extern s32 func_00273DF0();
extern Image *func_00272A68(u32);
extern s32 func_00273CF8(void *);
extern s32 func_00273D48(void *);
extern u32 func_00272678(Tex *);
extern void func_002610E8(Qword *, s32);
extern void func_002604D8(void);
extern void func_00260590(s32);
extern void func_00260808(void);
extern void func_00260A80(void);
extern void func_00260A08(void *, s32);
extern void func_00260A40(void);
extern s32 thTex_Get_ClutPt(s32, s32);
extern void func_00273A88(s32, s32);
extern void th_alphablend(Qword *);

s32 func_00273E40(Tex *t, Qword *pkt, s32 *pos, u32 clut, s32 flags) {
    Image *img;
    s32 psm;
    s32 tw;
    s32 th;
    s32 w;
    s32 h;
    s32 dbw;
    s32 dbp;
    s32 csa;
    s32 tfx;
    s32 n;
    s32 i;
    s32 paletted;
    n = *pos;
    psm = func_00273DF0(*((s32 *) (&t->pad1C[0])), 0);
    tfx = 0;
    csa = 0;
    if (t->loaded == 0) {
        img = func_00272A68(t->id);
        if (img == 0) {
            return 0;
        }
    }
    if (D_00DBCE54 == t->id) {
        if (clut == (-1)) {
            return 1;
        }
        if (D_002E8460 == clut) {
            return 1;
        }
        D_002E8460 = clut;
    } else {
        D_00DBCE54 = t->id;
        D_002E8460 = clut;
    }
    tw = 0;
    w = func_00273CF8(&t->gbix);
    h = func_00273D48(&t->gbix);
    for (i = 1; i < w; i *= 2) {
        tw++;
    }
    th = 0;
    for (i = 1; i < h; i *= 2) {
        th++;
    }
    dbw = (w + 0x3F) >> 6;
    dbp = t->loaded & 0x3FFF;
    if (t->loaded == 0) {
        s32 qwc = (img->size + 0xF) >> 4;
        s32 y = 0;
        s32 rows = h / ((qwc + 0x7FFE) / 0x7FFF);
        u8 *data = img->data;
        s32 left = h;
        dbp = D_00DBCE58;
        while (qwc > 0) {
            s32 len;
            pkt[n].lo.d = 0x1000000000000004;
            pkt[n].reg = 0x51;
            pkt[n].reg = 0xE;
            n++;
            pkt[n].reg = 0x50;
            pkt[n].lo.d = (((((u64) dbw) << 16) | (((u64) psm) << 56)) | ((((u64) dbp) << 32) | (((u64) psm) << 24))) | (((u64) dbw) << 48);
            n++;
            pkt[n].lo.d = 0;
            pkt[n].lo.d = (((u64) y) << 16) | (((u64) y) << 48);
            n++;
            pkt[n].lo.d = ((u64) w) | (((u64) ((left >= rows) ? (rows) : (left))) << 32);
            pkt[n].reg = 0x52;
            n++;
            pkt[n].reg = 0x53;
            len = (func_00272678(t) + 0xF) >> 4;
            n++;
            y += rows;
            pkt[n].reg = 0;
            pkt[n].lo.d = (len | 0x8000) | (((u64) 0x8000) << 44);
            func_002610E8(pkt, n + 1);
            func_002604D8();
            n = 0;
            qwc -= len;
            left -= rows;
            func_00260590(len);
            func_00260808();
            func_00260A80();
            func_00260A08(data, len);
            func_00260A40();
            data += len * 16;
        }
        if (flags & 4) {
            do {
            }
            while (0);
            return 1;
        }
    }
    paletted = 0;
    if (((t->format & 0x7F00) == 0x500) || ((t->format & 0x7F00) == 0x600)) {
        psm = 0x14;
        paletted = 1;
    } else
        if (((t->format & 0x7F00) == 0x700) || ((t->format & 0x7F00) == 0x800)) {
        psm = 0x13;
        paletted = 1;
    }
    if (paletted) {
        u32 c;
        if (clut == (-1)) {
            clut = 0;
        }
        c = thTex_Get_ClutPt(psm, clut);
        func_00273A88(psm, clut);
        csa = ((c << 5) | 0x20000000) | (0 << 24);
    }
    {
        f32 tmp_ = (((paletted) ? (7) : (6)) | 0x8000) | (((u64) 0x8000) << 45);
        pkt[n].lo.d = tmp_;
    }
    pkt[n].reg = 0xE;
    do {
    }
    while (0);
    n++;
    if (paletted) {
        pkt[n].reg = 0x3F;
        pkt[n].lo.d = 0;
        n++;
    }
    th_alphablend(&pkt[n]);
    n++;
    switch (D_002E8474) {
        case 1:
        case 3:
            tfx = 1;
            break;
        case 0:
        case 2:
            tfx = 0;
            break;
    }
    if (flags & 1) {
        tfx = 0;
    }
    {
        f32 tmp_ = ((dbp | (th << 30)) | (((psm & 0x3F) << 20) | ((dbw & 0x3F) << 14))) | ((tw & 0xF) << 26);
        pkt[n].lo.w[0] = tmp_;
    }
    pkt[n].lo.w[1] = (((th >> 2) & 3) | ((tfx << 3) | 4)) | csa;
    n++;
    pkt[n].reg = 6;
    pkt[n].reg = 0x14;
    pkt[n].lo.w[0] = (((flags & 2) ? (1) : (0)) << 5) | ((((flags & 2) ? (1) : (0)) << 6) | 1);
    pkt[n].lo.w[1] = 0;
    n++;
    pkt[n].reg = 0x3B;
    pkt[n].lo.w[1] = 0x80;
    pkt[n].lo.w[0] = 0;
    n++;
    pkt[n].reg = 0x49;
    pkt[n].lo.d = 0;
    n++;
    {
        s32 wms;
        s32 wmt;
        if (D_002E8468 == 3) {
            wms = 1;
            wmt = 1;
        } else
            if (D_002E8468 == 2) {
            wmt = 0;
            wms = 1;
        } else
            if (D_002E8468 == 1) {
            wms = 0;
            wmt = 1;
        } else {
            wms = 0;
            wmt = 0;
        }
        pkt[n].lo.w[0] = wms | (wmt << 2);
        pkt[n].reg = 8;
        pkt[n].lo.w[1] = 0;
    }
    func_002610E8(pkt, n + 1);
    *pos = 0;
    return 1;
}
