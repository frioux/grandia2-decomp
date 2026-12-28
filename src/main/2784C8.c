#include "common.h"

typedef struct {
    u8 pad[0x48];
    u8 q[0x60];
    s32 state;
} S;
typedef struct {
    char c[4];
} __attribute__((packed)) T;
extern T D_004018A0;
extern char D_003F3698[];
extern void videoDecBeginPut(S *, u32 *, s32 *, u32 *, s32 *);
extern s32 func_00278878(u32, s32, u32, s32, T *, s32, s32, s32);
extern void videoDecEndPut(const char *, s32);
extern void viBufFlush(void *);

s32 func_002784C8(S *s) {
    T tag = D_004018A0;
    u32 a0;
    s32 n0;
    u32 a1;
    s32 n1;
    s32 r;

    videoDecBeginPut(s, &a0, &n0, &a1, &n1);
    if (n0 + n1 < 4) {
        return 0;
    }
    r = func_00278878((a0 & 0xFFFFFFF) | 0x20000000, n0, (a1 & 0xFFFFFFF) | 0x20000000, n1, &tag, 4, 0, 0);
    videoDecEndPut(D_003F3698, r);
    viBufFlush(s->q);
    if (s->state == 0) {
        s->state = 2;
    }
    return 1;
}
