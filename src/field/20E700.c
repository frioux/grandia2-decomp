#include "common.h"

extern s32 func_00208AE0(s32);
extern s32 func_0020E648();
extern s32 func_0020E680(s32);
extern s32 D_0023AD4C;
extern s32 D_00248F70;

void func_0020E700(void) {
    s32 temp_v0;

    func_0020E648();
    temp_v0 = func_00208AE0(0x10000);
    func_0020E680(temp_v0);
    D_0023AD4C = temp_v0 + 0xFF00;
}

s32 func_0020E748(void) {
    return D_00248F70;
}

typedef struct  {
    u32 magic;
    s32 size;
    s32 value;
} S20E758Chunk;
typedef struct  {
    u8 pad0[8];
    s32 buffer;
} S20E758Tex;
typedef struct  {
    s32 count;
    s32 ids[1];
} S23A918;
extern S23A918 D_0023A918;
extern s32 D_0023A1F0[];
extern s32 D_0023AD20;
extern s32 func_00233D00(void *);
extern void func_002093F8(void *);
extern s32 func_00234278(void *);

void func_0020E758(u8 *data, s32 size) {
    u8 *end = data + size;
    S20E758Chunk *chunk;
    S20E758Tex *tex;
    s32 n;
    D_0023A918.count = 0;
    while ((data < end) && ((*((u32 *) data)) != 0)) {
        chunk = (S20E758Chunk *) data;
        if (chunk->magic == 0x58494247) {
            n = D_0023A918.count;
            D_0023A918.count = n + 1;
            D_0023A918.ids[n] = chunk->value;
            func_00233D00(chunk);
        }
        if (chunk->magic == 0x4332364C) {
            tex = (*((S20E758Tex *(**)(s32)) 0x1017A8))(chunk->value);
            (*((void (**)(S20E758Tex *, void *)) 0x103E30))(tex, chunk + 1);
            n = D_0023A918.count;
            D_0023A918.count = n + 1;
            D_0023A918.ids[n] = tex->buffer;
            func_00233D00(tex);
            (*((void (**)(S20E758Tex *)) 0x101798))(tex);
        }
        data = (data + chunk->size) + 8;
    }
    func_002093F8(D_0023A1F0);
    D_0023AD20 = func_00234278(&D_0023A918);
}
