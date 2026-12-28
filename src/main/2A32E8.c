#include "common.h"

void func_002A2CA8(void *, void *);
typedef struct Bigint {
    struct Bigint *_next;
} Bigint;
typedef struct {
    u8 pad[0x48];
    Bigint *_p5s;
} Reent;
Bigint *func_002A2CD8(Reent *, Bigint *, s32, s32);
Bigint *func_002A3080(Reent *, s32);
Bigint *func_002A30B8(Reent *, Bigint *, Bigint *);
extern s32 D_00400FA0[];
Bigint *func_002A32E8(Reent *ptr, Bigint *b, s32 k) {
    Bigint *b1, *p5, *p51;
    s32 i;

    if ((i = k & 3)) {
        b = func_002A2CD8(ptr, b, D_00400FA0[i - 1], 0);
    }
    if (!(k >>= 2)) {
        return b;
    }
    if (!(p5 = ptr->_p5s)) {
        p5 = ptr->_p5s = func_002A3080(ptr, 625);
        p5->_next = 0;
    }
    for (;;) {
        if (k & 1) {
            b1 = func_002A30B8(ptr, b, p5);
            func_002A2CA8(ptr, b);
            b = b1;
        }
        if (!(k >>= 1)) {
            break;
        }
        if (!(p51 = p5->_next)) {
            p51 = p5->_next = func_002A30B8(ptr, p5, p5);
            p51->_next = 0;
        }
        p5 = p51;
    }
    return b;
}
