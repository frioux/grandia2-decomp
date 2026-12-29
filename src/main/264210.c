#include "common.h"

s32 func_00264210(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;
    temp_v0_2 = arg0 != 0;
    temp_v0_2 = (arg1 != 0) ? (temp_v0_2 | 2) : (arg0 != 0);
    temp_v0 = temp_v0_2;
    return (arg2 != 0) ? (temp_v0 | 4) : (temp_v0);
}

typedef struct  {
    f32 m[16];
} Matrix;
typedef struct  {
    s32 command;
    s32 changed;
    u8 pad8[8];
    Matrix matrix;
} Packet;
typedef struct  {
    u8 pad0[0xC];
    s32 count;
    u32 texture;
    u8 pad14[2];
    u8 wrapS;
    u8 wrapT;
    u32 flags;
    u32 clamp;
    u8 pad20[0x10];
    u8 *data;
} Mesh;
typedef struct  {
    u32 flags;
    Matrix matrix;
    s32 view;
    u8 pad48[4];
    u16 format;
    u8 pad4E[0x16];
    s32 batches;
    Mesh *mesh;
} Model;
extern Packet D_00820D00;
extern u8 D_00820F80[];
extern s32 D_00845C68;
extern s32 D_008459D4;
extern s32 njBlendDstMode;
extern s32 njBlendSrcMode;
extern s32 D_002E8468;
extern s32 D_002E846C;
extern char D_003FD878[];
extern char D_003FD8A0[];
extern void scePrintf(char *, ...);
extern void func_002605A0();
extern void func_002605C8();
extern void func_00260828(s32);
extern void func_0026D268(s32);
extern void func_00260408(void);
extern void func_002603B8(void);
extern void func_00261130(u16);
extern s32 func_00264210(s32, s32, s32);
extern void func_00273E40(s32, void *, s32 *, s32, s32);
extern void func_002640D0(Model *, Mesh *, s32);
extern void func_0026A298(Mesh *);

void func_00264228(Model *m, s32 clip) {
    s32 size = 0;
    s32 changed;
    Mesh *mesh;
    u32 flags;
    u8 *data;
    s32 left;
    s32 i;
    if (m == 0) {
        scePrintf(D_003FD878);
    }
    D_00820D00.command = 4;
    D_00820D00.matrix = m->matrix;
    size = 5;
    if (D_00845C68 != m->view) {
        D_00845C68 = m->view;
        changed = 1;
        D_00820D00.changed = 1;
    } else {
        D_00820D00.changed = 0;
        changed = 0;
    }
    func_002605A0();
    func_002605C8(&D_00820D00, size);
    func_00260828(0x6C);
    if (changed) {
        func_0026D268(D_00845C68);
    }
    func_00260408();
    func_002603B8();
    mesh = m->mesh;
    if (m->flags & 0x40) {
        func_00261130(m->format);
    } else {
        u32 clamp = mesh->clamp;
        njBlendSrcMode = (clamp >> 4) & 0xF;
        njBlendDstMode = clamp & 0xF;
    }
    flags = mesh->flags;
    if (((((s32) flags) >> 2) & 1) != clip) {
        scePrintf(D_003FD8A0, (((s32) flags) >> 2) & 1, clip);
        if (clip) {
            flags = mesh->flags |= 4;
        } else {
            flags = mesh->flags &= 0xFFFFFFFB;
        }
    }
    if (flags & 2) {
        u32 texture = mesh->texture;
        if ((texture != 0xFFFFFFFE) && (texture != D_008459D4)) {
            D_008459D4 = texture;
            size = 0;
            D_002E8468 = mesh->wrapS;
            D_002E846C = mesh->wrapT;
            func_00273E40(D_008459D4, D_00820F80, &size, 0, func_00264210(mesh->flags & 4, 1, 0));
        }
    }
    func_002640D0(m, mesh, clip);
    data = mesh->data;
    if (mesh->flags & 0x100) {
        func_002605A0();
        func_002605C8(data, 10);
        func_00260828(0x6C);
        func_00260408();
        func_002603B8();
    } else
        if (m->batches == 1) {
        func_002605A0();
        func_002605C8(data, mesh->count);
        func_00260828(0x6C);
        func_00260408();
        func_002603B8();
    } else {
        left = mesh->count;
        for (i = 0; i < m->batches; i++) {
            s32 n;

            if (left >= 0xD2) {
                n = 0xD4;
                left -= 0xD4;
            } else {
                n = left;
            }
            func_002605A0();
            func_002605C8(data, n);
            func_00260828(0x6C);
            func_00260408();
            func_002603B8();
            data += n * 16;
        }
    }
    func_0026A298(m->mesh);
}
