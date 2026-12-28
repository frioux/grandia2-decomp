#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccSwitch {
    s16 target;
    s16 mode;
    s16 id;
    s16 part;
    s16 last;
    u8 padA[2];
    s16 interval;
    s16 ramp;
    s16 sound;
    s16 cur;
    s16 wait;
} OccSwitch;

typedef struct SwPart {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x28];
    void *child;
} SwPart;

typedef struct SwModel {
    u8 pad0[4];
    s32 flags;
} SwModel;

typedef struct SwChr {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    void *model;
} SwChr;

typedef struct SwEnemy {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x1A];
    void *model;
} SwEnemy;

typedef struct SwNear {
    u8 pad0[4];
    s16 id;
    u8 pad6[6];
    u16 flags;
} SwNear;

typedef struct SwLight {
    u8 pad0[3];
    u8 bits;
} SwLight;

typedef struct SwFlare {
    u8 pad0[5];
    u8 bits;
} SwFlare;

typedef struct SwObj {
    u8 pad0[4];
    u16 flags;
} SwObj;

typedef struct SwItem {
    u8 pad0[4];
    s8 type;
    u8 pad5[3];
    u16 flags;
} SwItem;

typedef struct SwCam {
    s16 bits;
    s16 other;
} SwCam;

typedef f32 Vec4[4] __attribute__((aligned(16)));

SwModel *func_0020DD80(s32);
SwPart *func_00216C98(void *, s32);
void OccPartTreeSetFlags(void *, s32, s32);
void *func_001E1B18(s32);
void func_001E2128(void *);
void func_001E2138(void *);
s32 func_001E2148(void *);
SwNear *func_0019C2C0(s32);
SwLight *FldPointLightGet(s32);
void func_001E7A40(SwLight *);
void func_001E7A50(SwLight *);
void OccWake(s16);
void func_001E40D8(s16);
void func_001E4128(s16);
void OccsWake(s16);
void func_001F3070(s16);
void OccsSleep(s16);
SwChr *ChrTenantGet(s32);
SwEnemy *func_0020D248(s32);
s32 func_002220B0();
s32 func_002220C8();
SwFlare *func_0021F738(s16);
SwObj *func_00228828(s32);
SwObj *func_002287B0(s32);
void func_00228980(s32, s32);
SwItem *func_001F3BD0(s16);
void func_00224B10(s16 *, s16 *, f32 *, f32 *);
void func_00224BC8(s16);

void func_001EAD90(OccEntry *o) {
    OccSwitch *s = (OccSwitch *)((u8 *)(o) + 0x20);
    s32 i;
    SwModel *c;
    SwChr *m;
    SwEnemy *n;
    SwPart *e;
    /* The camera cases share their buffers; declaring them here gives the
     * original's stack layout. */
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    SwCam c30;
    Vec4 v4;
    Vec4 v5;
    SwCam c6[2];
    Vec4 v7;
    SwCam c8[3];

    switch (s->mode) {
    case 0:
        switch (((OccSwitch *)((u8 *)(o) + 0x20))->target) {
        case 0:
            if (o->flags & 0x100) {
                c = func_0020DD80(s->id);
                if (c != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = func_00216C98(c, i);
                        if (e != 0) {
                            e->flags |= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 0);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i <= s->last; i++) {
                SwModel *c = func_0020DD80(s->id + i);
                if (c != 0) {
                    c->flags |= 8;
                }
            }
            }
            break;
        case 1:
            for (i = 0; i <= s->last; i++) {
                void *h = func_001E1B18(s->id + i);
                if (h != 0) {
                    func_001E2138(h);
                }
            }
            break;
        case 2:
            for (i = 0; i <= s->last; i++) {
                SwNear *h = func_0019C2C0(s->id + i);
                if (h != 0) {
                    h->flags = (s16)h->flags & ~1;
                    (*(s32 (**)(s32, s8 *))0x10222C)(h->id, (s8 *)v0);
                    if (((s8 *)v0)[0] == 3) {
                        (*(void (**)(s32))0x102240)(h->id);
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i <= s->last; i++) {
                SwLight *h = FldPointLightGet(s->id + i);
                if (h != 0) {
                    func_001E7A50(h);
                }
            }
            break;
        case 4:
            for (i = 0; i <= s->last; i++) {
                func_001E40D8(s->id + i);
            }
            break;
        case 5:
            for (i = 0; i <= s->last; i++) {
                func_001F3070(s->id + i);
            }
            break;
        case 6:
            if (o->flags & 0x100) {
                m = ChrTenantGet(s->id);
                if (m != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = func_00216C98(m->model, i);
                        if (e != 0) {
                            e->flags |= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 0);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                m = ChrTenantGet(s->id + i);
                if (m != 0) {
                    m->flags = (s16)m->flags & ~1;
                }
            }
            }
            break;
        case 7:
            if (o->flags & 0x100) {
                n = func_0020D248(s->id);
                if (n != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = func_00216C98(n->model, i);
                        if (e != 0) {
                            e->flags |= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 0);
                                }
                            }
                        }
                    }
                }
            } else {
                n = func_0020D248(s->id);
                if (n != 0) {
                    n->flags &= ~1;
                }
            }
            break;
        case 8:
            for (i = 0; i <= s->last; i++) {
                func_001E4128(s->id + i);
            }
            break;
        case 9:
            for (i = 0; i <= s->last; i++) {
                OccsSleep(s->id + i);
            }
            break;
        case 10:
            func_002220C8();
        case 11:
            {
                SwFlare *f = func_0021F738(s->id);
                if (f != 0) {
                    f->bits &= ~2;
                }
            }
            break;
        case 12:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = func_00228828(s->id + i);
                if (h != 0) {
                    h->flags = (s16)h->flags & ~1;
                }
            }
            break;
        case 13:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = func_002287B0(s->id + i);
                if (h != 0) {
                    h->flags = (s16)h->flags & ~1;
                }
            }
            break;
        case 14:
            for (i = 0; i <= s->last; i++) {
                SwItem *t = func_001F3BD0(s->id + i);
                if (t != 0) {
                    if (t->type == 3) {
                        t->flags = (s16)t->flags & ~3;
                    } else {
                        t->flags = (s16)t->flags & ~2;
                    }
                }
            }
            break;
        case 15:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = func_002287B0(s->id + i);
                if (h != 0) {
                    h->flags = (s16)h->flags & ~0x10;
                }
            }
            break;
        case 16:
            {
            func_00224B10(&c30.bits, &c30.other, v1, v2);
            c30.bits &= ~(1 << s->id);
            func_00224BC8(c30.bits);
        }
            break;
        case 17:
            {
            func_00224B10(&c6[0].bits, &c6[0].other, v4, v5);
            c6[0].bits &= ~(u16)s->id;
            func_00224BC8(c6[0].bits);
        }
            break;
        }
        break;
    case 1:
        switch (((OccSwitch *)((u8 *)(o) + 0x20))->target) {
        case 0:
            if (o->flags & 0x100) {
                SwModel *c = func_0020DD80(s->id);
                if (c != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = func_00216C98(c, i);
                        if (e != 0) {
                            e->flags &= ~8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 1);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i <= s->last; i++) {
                SwModel *c = func_0020DD80(s->id + i);
                if (c != 0) {
                    c->flags &= ~8;
                }
            }
            }
            break;
        case 1:
            for (i = 0; i <= s->last; i++) {
                void *h = func_001E1B18(s->id + i);
                if (h != 0) {
                    func_001E2128(h);
                }
            }
            break;
        case 2:
            for (i = 0; i <= s->last; i++) {
                SwNear *h = func_0019C2C0(s->id + i);
                if (h != 0) {
                    h->flags |= 1;
                }
            }
            break;
        case 3:
            for (i = 0; i <= s->last; i++) {
                SwLight *h = FldPointLightGet(s->id + i);
                if (h != 0) {
                    func_001E7A40(h);
                }
            }
            break;
        case 4:
            for (i = 0; i <= s->last; i++) {
                OccWake(s->id + i);
            }
            break;
        case 5:
            for (i = 0; i <= s->last; i++) {
                OccsWake(s->id + i);
            }
            break;
        case 6:
            if (o->flags & 0x100) {
                m = ChrTenantGet(s->id);
                if (m != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = func_00216C98(m->model, i);
                        if (e != 0) {
                            e->flags &= ~8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 1);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                m = ChrTenantGet(s->id + i);
                if (m != 0) {
                    m->flags |= 1;
                }
            }
            }
            break;
        case 7:
            if (o->flags & 0x100) {
                n = func_0020D248(s->id);
                if (n != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = func_00216C98(n->model, i);
                        if (e != 0) {
                            e->flags &= ~8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 1);
                                }
                            }
                        }
                    }
                }
            } else {
                n = func_0020D248(s->id);
                if (n != 0) {
                    n->flags |= 1;
                }
            }
            break;
        case 10:
            func_002220B0();
        case 11:
            {
                SwFlare *f = func_0021F738(s->id);
                if (f != 0) {
                    f->bits |= 2;
                }
            }
            break;
        case 12:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = func_00228828(s->id + i);
                if (h != 0) {
                    h->flags |= 1;
                }
            }
            break;
        case 13:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = func_002287B0(s->id + i);
                if (h != 0) {
                    h->flags |= 1;
                    if (((OccSwitch *)s)->sound > 0) {
                        func_00228980(s->id, s->sound);
                    }
                }
            }
            break;
        case 14:
            for (i = 0; i <= s->last; i++) {
                SwItem *t = func_001F3BD0(s->id + i);
                if (t != 0) {
                    if (t->type == 3) {
                        t->flags |= 1;
                    } else {
                        t->flags |= 2;
                    }
                }
            }
            break;
        case 15:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = func_002287B0(s->id + i);
                if (h != 0) {
                    h->flags |= 0x10;
                }
            }
            break;
        case 16:
            {
            func_00224B10(&c6[1].bits, &c6[1].other, v4, v0);
            c6[1].bits |= 1 << s->id;
            func_00224BC8(c6[1].bits);
        }
            break;
        case 17:
            {
            func_00224B10(&c8[0].bits, &c8[0].other, v1, v7);
            c8[0].bits |= (u16)s->id;
            func_00224BC8(c8[0].bits);
        }
            break;
        }
        break;
    case 2:
        if (s->wait > 0) {
            s->wait--;
            o->timer++;
            break;
        }
        switch (s->ramp) {
        case 0:
            break;
        case 1:
            if (s->cur > 0) {
                s->cur--;
            }
            break;
        case 2:
            if (s->cur < s->interval) {
                s->cur++;
            }
            break;
        }
        s->wait = s->cur;
        switch (s->target) {
        case 0:
            if (o->flags & 0x100) {
                c = func_0020DD80(s->id);
                if (c != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = func_00216C98(c, i);
                        if (e != 0) {
                            e->flags ^= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 2);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i <= s->last; i++) {
                SwModel *c = func_0020DD80(s->id + i);
                if (c != 0) {
                    c->flags ^= 8;
                }
            }
            }
            break;
        case 1:
            for (i = 0; i <= s->last; i++) {
                void *h = func_001E1B18(s->id + i);
                if (h != 0) {
                    if (func_001E2148(h) == 0) {
                        func_001E2128(h);
                    } else {
                        func_001E2138(h);
                    }
                }
            }
            break;
        case 2:
            for (i = 0; i <= s->last; i++) {
                SwNear *h = func_0019C2C0(s->id + i);
                if (h != 0) {
                    if (h->flags & 1) {
                        h->flags = (s16)h->flags & ~1;
                        (*(s32 (**)(s32, s8 *))0x10222C)(h->id, (s8 *)v4);
                        if (((s8 *)v4)[0] == 3) {
                            (*(void (**)(s32))0x102240)(h->id);
                        }
                    } else {
                        h->flags |= 1;
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i <= s->last; i++) {
                SwLight *h = FldPointLightGet(s->id + i);
                if (h != 0) {
                    if (h->bits & 1) {
                        func_001E7A50(h);
                    } else {
                        func_001E7A40(h);
                    }
                }
            }
            break;
        case 6:
            if (o->flags & 0x100) {
                m = ChrTenantGet(s->id);
                if (m != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = func_00216C98(m->model, i);
                        if (e != 0) {
                            e->flags ^= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 2);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                m = ChrTenantGet(s->id + i);
                if (m != 0) {
                    m->flags ^= 1;
                }
            }
            }
            break;
        case 7:
            if (o->flags & 0x100) {
                n = func_0020D248(s->id);
                if (n != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = func_00216C98(n->model, i);
                        if (e != 0) {
                            e->flags ^= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 2);
                                }
                            }
                        }
                    }
                }
            } else {
                n = func_0020D248(s->id);
                if (n != 0) {
                    n->flags ^= 1;
                }
            }
            break;
        case 12:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = func_00228828(s->id + i);
                if (h != 0) {
                    h->flags ^= 1;
                }
            }
            break;
        case 13:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = func_002287B0(s->id + i);
                if (h != 0) {
                    h->flags ^= 1;
                }
            }
            break;
        case 14:
            for (i = 0; i <= s->last; i++) {
                SwItem *t = func_001F3BD0(s->id + i);
                if (t != 0) {
                    if (t->type == 3) {
                        t->flags ^= 1;
                    } else {
                        t->flags ^= 2;
                    }
                }
            }
            break;
        case 15:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = func_002287B0(s->id + i);
                if (h != 0) {
                    h->flags ^= 0x10;
                }
            }
            break;
        case 16:
            {
            func_00224B10(&c8[1].bits, &c8[1].other, v4, v7);
            c8[1].bits ^= 1 << s->id;
            func_00224BC8(c8[1].bits);
        }
            break;
        case 17:
            {
            func_00224B10(&c8[2].bits, &c8[2].other, v0, v1);
            c8[2].bits ^= (u16)s->id;
            func_00224BC8(c8[2].bits);
        }
            break;
        }
        break;
    }
}
