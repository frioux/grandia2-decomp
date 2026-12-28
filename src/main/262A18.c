#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s16 glyph;
    u8 pad16[2];
    u32 flags;
} Node;

typedef struct {
    s32 unk0;
    s32 count;
    Node *nodes;
    u32 flags;
} Ctx;

extern Ctx *D_00BB8AFC;
extern u32 D_008459D4;
extern s32 D_002E6E74;
extern s16 *D_002E6E78[];
extern s32 D_002E7114;
extern char D_003FD708[];
extern char D_003FD730[];
extern char D_003FD758[];
extern s32 func_00272240(u16, s32);
extern u32 func_002745D8(u32);
extern void func_00261130(u16);
extern void func_00261308(u32);
extern void func_00261390(u32);
extern void func_002613F8(u32);
extern void func_00261460(s16 *);
extern Node *entry_strip_header(Node *);
extern void func_00261998(Node *, s32, f32, s16 *, s32);
extern void scePrintf(char *, ...);

/* Carry out a polygon list: state changes and runs of polygons. */
void func_00262A18(s16 *list, s32 clip) {
    s32 op;
    s32 code;
    s32 length;
    s32 type;
    s32 texture;
    s16 *strips;
    Node *node;
    f32 scale;

    while ((op = *list++) != 0xFF) {
        code = op & 0xFF;
        if (code < 8) {
            if (code == 4) {
                op = (op >> 8) & 0xFF;
                D_002E6E74++;
                D_002E6E78[op] = list;
                D_00BB8AFC->flags |= 0x20;
                break;
            } else if (code == 5) {
                op = (op >> 8) & 0xFF;
                func_00262A18(D_002E6E78[op], clip);
                if (--D_002E6E74 < 0) {
                    for (;;) {
                    }
                }
            }
        } else if (code < 16) {
            if (code == 8) {
                s32 n = *list++;

                func_00272240(op, n);
                D_008459D4 = func_002745D8(n & 0xFFFF1FFF);
            }
        } else if (code < 32) {
            length = *list++;
            if (code == 0x17) {
                func_00261130(op);
                func_00261308(*(u32 *)list);
                func_00261390(*(u32 *)(list + 2));
                func_002613F8(*(u32 *)(list + 4));
            } else if (code == 0x11) {
                func_00261130(op);
                func_00261308(*(u32 *)list);
            } else if (code == 0x12) {
                func_00261130(op);
                func_00261390(*(u32 *)list);
            } else if (code == 0x13) {
                func_00261130(op);
                func_00261308(*(u32 *)list);
                func_00261390(*(u32 *)(list + 2));
            } else if (code == 0x14) {
                func_00261130(op);
                func_002613F8(*(u32 *)list);
            } else if (code == 0x15) {
                func_00261130(op);
                func_00261308(*(u32 *)list);
                func_002613F8(*(u32 *)(list + 2));
            } else {
                scePrintf(D_003FD708, code);
            }
            list += length;
        } else if (code < 64) {
            length = *list++;
            if (code == 0x38) {
                D_00BB8AFC->flags |= 0x10;
                if (D_002E7114 == 0) {
                    D_002E7114 = 1;
                    func_00261460(list);
                }
            } else {
                scePrintf(D_003FD730, code);
            }
            list += length;
        } else {
            length = *(u16 *)list++;
            type = op;
            texture = *list++;
            if (op & 0x8000) {
                type = op & 0x7FFF;
                D_00BB8AFC->flags |= 0x320;
            }
            node = entry_strip_header(D_00BB8AFC->nodes);
            D_00BB8AFC->count++;
            if (D_00BB8AFC->nodes == 0) {
                D_00BB8AFC->nodes = node;
            }
            node->glyph = type;
            if (code == 0x40) {
                scale = 1.0f;
            } else if ((u32)(code - 0x41) < 2) {
                node->flags |= 2;
                scale = 1.0f / 1023.0f;
                if (code == 0x41) {
                    scale = 0.0039215698f;
                }
            } else {
                scePrintf(D_003FD758, code);
            }
            func_00261998(node, texture, scale, list, clip);
            list += length - 1;
        }
    }
}
