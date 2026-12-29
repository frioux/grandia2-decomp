/* Rewriting model data: copying vertex and polygon lists, scrolling texture coordinates, jitter. */
#include "common.h"
#include "slots.h"

typedef struct {
    s32 *vlist;
    s16 *plist;
} ChunkModel;

typedef struct ScrollNode {
    u32 evalflags;
    ChunkModel *model;
    u8 unk8[0x24];
    struct ScrollNode *child;   /* +0x2C */
    struct ScrollNode *sibling; /* +0x30 */
} ScrollNode;

extern s32 BattleAlloc(s32);

void ModelPlistScrollUv(s16 *list, s16 du, s16 dv);

/* The length in words of a list of chunks, its end mark included. */
s32 ChunkVListSize(s32 *chunk) {
    s32 size = 0;
    s32 count;

    for (;;) {
        if ((*chunk & 0xFFFF) == 0xFF) {
            return size + 1;
        }
        count = *chunk >> 16;
        size += count + 1;
        chunk += count + 1;
    }
}

/* The length in halfwords of a list of chunks, its end mark included. */
s32 ChunkPListSize(s16 *chunk) {
    s32 size = 0;
    s32 type;
    s32 count;

    for (;;) {
        type = *(u8 *)chunk;
        if (type < 8) {
            chunk++;
            size++;
        } else if (type < 16) {
            chunk += 2;
            size += 2;
        } else if (type == 0xFF) {
            return size + 1;
        } else {
            chunk++;
            size++;
            count = *chunk;
            size += count + 1;
            chunk += count + 1;
        }
    }
}

s32 ModelVlistCopy(s32 list) {
    s32 copy;
    s32 size;

    size = ChunkVListSize((s32 *)list);
    copy = BattleAlloc(size * 4);
    njMemCopy4(copy, list, size);
    return copy;
}

s32 ModelPlistCopy(s32 list) {
    s32 copy;
    s32 size;

    size = ChunkPListSize((s16 *)list);
    copy = BattleAlloc(size * 2);
    njMemCopy2(copy, list, size);
    return copy;
}

/* Scrolls the texture coordinates of every model in a tree. */
void ModelTreeScrollUv(ScrollNode *node, s16 du, s16 dv) {
    if (node->model != 0) {
        ModelPlistScrollUv(node->model->plist, du, dv);
    }
    if (node->child != 0) {
        ModelTreeScrollUv(node->child, du, dv);
    }
    if (node->sibling != 0) {
        ModelTreeScrollUv(node->sibling, du, dv);
    }
}

/* Moves the texture coordinates of a chunk list's strips by (du, dv), a turn at
   most away from 0. A chunk already moved has bit 15 set. */
void ModelPlistScrollUv(s16 *list, s16 du, s16 dv) {
    u16 *cmd = (u16 *)list;
    u16 word;
    s32 op;
    s16 *p;
    s16 count;
    s32 strips;
    s32 flags;

    goto next;
    for (;;) {
        switch (op) {
        case 0x42:
            du <<= 2;
            dv <<= 2;
        case 0x41:
            *cmd = word | 0x8000;
            p = (s16 *)cmd + 3;
            flags = (((s16 *)cmd)[2] & 0xC000) >> 14;
            count = p[2];
            if (count > 0x1000) {
                du -= 0x1000;
            } else if (count < -0x1000) {
                du += 0x1000;
            }
            if (p[3] > 0x1000) {
                dv -= 0x1000;
            } else if (p[3] < -0x1000) {
                dv += 0x1000;
            }
            strips = cmd[2] & 0x3FFF;
            cmd++;
            for (; strips > 0; strips--) {
                count = *p;
                if (count < 0) {
                    count = -count;
                }
                p += 2;
                count -= 2;
                *p += du;
                p++;
                *p += dv;
                p += 2;
                *p += du;
                p++;
                *p += dv;
                p++;
                while (count > 0) {
                    p++;
                    count--;
                    *p += du;
                    p++;
                    *p += dv;
                    p++;
                    p += flags;
                }
            }
            break;
        default:
            cmd++;
            break;
        }
        cmd += *(s16 *)cmd + 1;
    next:
        word = *cmd;
        op = word & 0xFF;
        if (op < 8) {
            cmd += 1;
            goto next;
        }
        if (op < 16) {
            cmd += 2;
            goto next;
        }
        if (op == 0xFF) {
            break;
        }
    }
}

/* Shakes every vertex of a model about where it rests. */
void ModelVlistJitter(s32 *part, s32 *rest, f32 width, f32 height, f32 depth) {
    f32 *to;
    f32 *from;
    f32 offset;
    s32 count;
    s32 a;
    s32 b;
    f32 r;
    f32 t;

    for (;;) {
        if ((*part & 0xFFFF) == 0xFF) {
            break;
        }
        switch (*part & 0xFFFF) {
        case 0x29:
        case 0x2A:
            count = ((s16 *)part)[3];
            to = (f32 *)(part + 2);
            from = (f32 *)(rest + 2);
            while (count > 0) {
                offset = (*to - *from) / (width + width);
                offset = (f32)((s32 (*)(void)) *(s32 *)syRandSlot)() * (1.0f / 32768.0f) * (0.5f - offset) +
                    (f32)((s32 (*)(void)) *(s32 *)syRandSlot)() * (1.0f / 32768.0f) * (-0.5f - offset);
                *to++ = *from++ + offset * 0.5f * width;
                offset = (*to - *from) / (height + height);
                a = ((s32 (*)(void)) *(s32 *)syRandSlot)();
                b = ((s32 (*)(void)) *(s32 *)syRandSlot)();
                t = (f32)b * (1.0f / 32768.0f);
                r = (f32)a * (1.0f / 32768.0f);
                offset = r * (0.5f - offset) + t * (-0.5f - offset);
                *to++ = *from++ + offset * 0.5f * height;
                offset = (*to - *from) / (depth + depth);
                offset = (f32)((s32 (*)(void)) *(s32 *)syRandSlot)() * (1.0f / 32768.0f) * (0.5f - offset) +
                    (f32)((s32 (*)(void)) *(s32 *)syRandSlot)() * (1.0f / 32768.0f) * (-0.5f - offset);
                *to++ = *from++ + offset * 0.5f * depth;
                switch (*part & 0xFFFF) {
                case 0x29:
                    to += 3;
                    from += 3;
                    break;
                case 0x2A:
                    to += 4;
                    from += 4;
                    break;
                }
                count--;
            }
            break;
        }
        rest += (*part >> 16) + 1;
        part += (*part >> 16) + 1;
    }
}
