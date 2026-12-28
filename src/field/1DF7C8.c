#include "common.h"

typedef struct Op {
    u8 pad0[6];
    s8 type;
} Op;

s32 func_001DF850(void *, void *, Op *);
s32 func_001E0100(void *, void *, Op *);
s32 func_001DFE78(void *, void *, Op *);

s32 func_001DF7C8(void *a, void *b, Op *c) {
    switch (c->type) {
    case 0:
        return func_001DF850(a, b, c);
    case 1:
        return func_001E0100(a, b, c);
    case 2:
        return func_001DFE78(a, b, c);
    case 3:
        return 1;
    }
}
