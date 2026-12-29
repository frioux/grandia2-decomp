/* score 2360, 190 rows differ: 1620 bytes against the disc's 1624. */
#include "common.h"

typedef struct  {
    void *data;
    u8 pad4[4];
    u16 unk8;
    u16 flags;
} Motion;
typedef struct  {
    void *keys[1];
    s32 count[1];
} Mk1;
typedef struct  {
    void *keys[2];
    s32 count[2];
} Mk2;
typedef struct  {
    void *keys[3];
    s32 count[3];
} Mk3;
typedef struct  {
    void *keys[4];
    s32 count[4];
} Mk4;
typedef struct  {
    void *keys[5];
    s32 count[5];
} Mk5;
typedef struct  {
    u32 time;
    u8 pad[0xC];
} K16;
typedef struct  {
    u32 time;
    u8 pad[0x10];
} K20;
typedef struct  {
    u32 time;
    u8 pad[4];
} K8;
extern s32 njCnkMotionNode;
extern s32 thShapeNodeIndex;
extern s32 thMotionKeyIndex(Motion *, s32);
extern void scePrintf(const char *, ...);
extern char D_003FD7B8[];
extern char D_003FD7F8[];
extern char D_003FD828[];

s32 __th_getkeypt_main(Motion *m, s32 type, f32 t, void **prev, void **next) {
    s32 count = 0;
    void *keys = 0;
    s32 node = njCnkMotionNode;
    s32 idx;
    s32 n;
    s32 i;
    if (m != 0) {
        n = m->flags & 0xF;
        idx = thMotionKeyIndex(m, type);
        if ((type == 0x10) || (type == 0x20)) {
            node = thShapeNodeIndex;
        }
        do {
            if ((idx >= 0) && (idx < n)) {
                switch (n) {
                    case 1: {
                        Mk1 *p = &((Mk1 *) m->data)[node];
                        count = p->count[idx];
                        keys = p->keys[idx];
                        break;
                    }
                    case 2: {
                        Mk2 *p = &((Mk2 *) m->data)[node];
                        count = p->count[idx];
                        keys = p->keys[idx];
                        break;
                    }
                    case 3: {
                        Mk3 *p = &((Mk3 *) m->data)[node];
                        keys = p->keys[idx];
                        count = p->count[idx];
                        break;
                    }
                    case 4: {
                        Mk4 *p = &((Mk4 *) m->data)[node];
                        count = p->count[idx];
                        keys = p->keys[idx];
                        break;
                    }
                    case 5: {
                        Mk5 *p = &((Mk5 *) m->data)[node];
                        keys = p->keys[idx];
                        count = p->count[idx];
                        break;
                    }
                }
                do {
                    if (keys != 0) {
                        if ((((type == 1) || (type == 4)) || (type == 8)) || (type == 0x40)) {
                            for (i = 0; i < count; i++) {
                                do {
                                    if (i == (count - 1)) {
                                        *prev = &((K16 *) keys)[i];
                                        *next = (K16 *) keys;
                                        return 1;
                                    }
                                }
                                while (0);
                                if ((((K16 *) keys)[i].time <= t) && (t < ((K16 *) keys)[i + 1].time)) {
                                    *prev = &((K16 *) keys)[i];
                                    *next = &((K16 *) keys)[i + 1];
                                    return 1;
                                }
                            }
                            return 0;
                        } else
                            if (type == 0x2000) {
                            for (i = 0; i < count; i++) {
                                do {
                                    if (i == (count - 1)) {
                                        *prev = &((K20 *) keys)[i];
                                        *next = (K20 *) keys;
                                        return 1;
                                    }
                                }
                                while (0);
                                if ((((K20 *) keys)[i].time <= t) && (t < ((K20 *) keys)[i + 1].time)) {
                                    *prev = &((K20 *) keys)[i];
                                    *next = &((K20 *) keys)[i + 1];
                                    return 1;
                                }
                            }
                            return 0;
                        } else
                            if (type == 2) {
                            for (i = 0; i < count; i++) {
                                do {
                                    if (i == (count - 1)) {
                                        *prev = &((K16 *) keys)[i];
                                        *next = (K16 *) keys;
                                        return 1;
                                    }
                                }
                                while (0);
                                if ((((K16 *) keys)[i].time <= t) && (t < ((K16 *) keys)[i + 1].time)) {
                                    *prev = &((K16 *) keys)[i];
                                    *next = &((K16 *) keys)[i + 1];
                                    return 1;
                                }
                            }
                            return 0;
                        } else
                            if ((type == 0x80) || (type == 0x100)) {
                            for (i = 0; i < count; i++) {
                                if (i == (count - 1)) {
                                    *prev = &((K8 *) keys)[i];
                                    *next = (K8 *) keys;
                                    return 1;
                                }
                                if ((((K8 *) keys)[i].time <= t) && (t < ((K8 *) keys)[i + 1].time)) {
                                    *prev = &((K8 *) keys)[i];
                                    *next = &((K8 *) keys)[i + 1];
                                    return 1;
                                }
                            }
                            return 0;
                        } else
                            if ((type == 0x10) || (type == 0x20)) {
                            if (count > 0x2710) {
                                scePrintf(D_003FD7B8, count);
                                scePrintf(D_003FD7F8, m, m->data, node, idx, ((s32 *) m->data)[1], m->unk8, m->flags, n);
                                return 0;
                            }
                            for (i = 0; i < count; i++) {
                                if (i == (count - 1)) {
                                    *prev = &((K8 *) keys)[i];
                                    *next = (K8 *) keys;
                                    return 1;
                                }
                                if ((((K8 *) keys)[i].time <= t) && (t < ((K8 *) keys)[i + 1].time)) {
                                    *prev = &((K8 *) keys)[i];
                                    *next = &((K8 *) keys)[i + 1];
                                    return 1;
                                }
                            }
                            return 0;
                        } else {
                            scePrintf(D_003FD828, type);
                        }
                    }
                }
                while (0);
            }
        }
        while (0);
    }
    return 0;
}
