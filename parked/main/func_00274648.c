/* score 2580: same size, the saved registers and extra copies of an address differ. */
#include "common.h"

typedef struct  {
    s32 id;
    u32 page;
    u8 pad8[0x10];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u32 width;
    u32 height;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 pad38[8];
    u16 unk40;
    u8 pad42[2];
} Texture;
typedef struct  {
    u8 pad0[0x10];
    u32 pressed;
} Pad;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Vertex;
extern Texture *D_002E6D1C;
extern u32 D_002E6D20;
extern s32 D_003E99F0;
extern s32 D_003E99F4;
extern s32 D_003E99F8;
extern s32 D_00DBCE5C;
extern char D_003FE740[];
extern char D_003FE788[];
extern char D_003FE798[];
extern Pad *func_0025EAD0();
extern s32 scePrintf();
extern void func_00258C70(Vertex *, s32, s32, s32);

void func_00274648(void) {
    Vertex q[4];
    Pad *pad;
    Texture *t;
    f32 z;
    f32 right;
    f32 bottom;
    u32 page;
    pad = func_0025EAD0(0, 0);
    z = 30000.0f;
    if (pad->pressed & 0x100) {
        D_003E99F4 = (D_003E99F4 + 1) & 1;
    }
    if (!D_003E99F4) {
        return;
    }
    if ((pad->pressed & 0x4000) && (D_003E99F0 > 0)) {
        D_00DBCE5C = D_003E99F0;
        if ((D_002E6D1C[--D_003E99F0].id == (-1)) && (D_003E99F0 >= 0))
            do {
        }
        while ((D_002E6D1C[--D_003E99F0].id == (-1)) && (D_003E99F0 >= 0));
        if (D_003E99F0 < 0) {
            D_003E99F0 = D_00DBCE5C;
        }
        t = &D_002E6D1C[D_003E99F0];
        scePrintf(D_003FE740, D_003E99F0, t->unk34, t->width, t->height, t->unk2C, t->unk18, t->unk1C, t->id, t->unk40);
        {
            u32 shown = D_002E6D1C[D_003E99F0].page;
            if (shown < 64) {
                D_003E99F8 = shown;
                scePrintf(D_003FE788, shown);
            }
        }
    }
    do {
        if ((pad->pressed & 0x8000) && (((u32) D_003E99F0) < D_002E6D20)) {
            D_00DBCE5C = D_003E99F0;
            if ((D_002E6D1C[++D_003E99F0].id == (-1)) && (((u32) D_003E99F0) < D_002E6D20))
                do {
            }
            while ((D_002E6D1C[++D_003E99F0].id == (-1)) && (((u32) D_003E99F0) < D_002E6D20));
            if (!(((u32) D_003E99F0) < D_002E6D20)) {
                D_003E99F0 = D_00DBCE5C;
            }
            t = &D_002E6D1C[D_003E99F0];
            scePrintf(D_003FE798, D_003E99F0, t->unk34, t->width, t->height, t->unk2C, t->unk18, t->unk1C, t->id, t->unk40, q);
            {
                u32 shown = D_002E6D1C[D_003E99F0].page;
                if (shown < 64) {
                    D_003E99F8 = shown;
                    scePrintf(D_003FE788, shown);
                }
            }
        }
    }
    while (0);
    if ((pad->pressed & 0x1000) && (D_003E99F8 > 0)) {
        D_003E99F8--;
        scePrintf(D_003FE788, D_003E99F8);
    }
    if ((pad->pressed & 0x2000) && (D_003E99F8 < 63)) {
        D_003E99F8++;
        scePrintf(D_003FE788, D_003E99F8);
    }
    if (D_002E6D1C[D_003E99F0].id == (-1)) {
        return;
    }
    right = (f32) D_002E6D1C[D_003E99F0].width;
    bottom = (f32) D_002E6D1C[D_003E99F0].height;
    q[0].x = 64.0f;
    q[0].y = 64.0f;
    q[0].z = z;
    q[0].u = 0.0f;
    q[0].v = 0.0f;
    q[0].color = 0xFFFFFFFF;
    q[1].x = 64.0f;
    q[1].y = bottom + 64.0f;
    q[1].z = z;
    q[1].u = 0.0f;
    q[1].v = 1.0f;
    q[1].color = 0xFFFFFFFF;
    q[2].x = right + 64.0f;
    q[2].y = 64.0f;
    q[2].z = z;
    q[2].u = 1.0f;
    q[2].v = 0.0f;
    q[2].color = 0xFFFFFFFF;
    q[3].x = right + 64.0f;
    q[3].y = bottom + 64.0f;
    q[3].z = z;
    q[3].u = 1.0f;
    q[3].v = 1.0f;
    q[3].color = 0xFFFFFFFF;
    page = D_002E6D1C[D_003E99F0].page;
    D_002E6D1C[D_003E99F0].page = D_003E99F8;
    func_00258C70(q, 4, D_002E6D1C[D_003E99F0].id, 0);
    D_002E6D1C[D_003E99F0].page = page;
}
