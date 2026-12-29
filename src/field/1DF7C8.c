#include "common.h"

typedef struct Op {
    u8 pad0[6];
    s8 type;
} Op;

s32 MapHtaHitBox(void *, void *, Op *);
s32 MapHtaHitCapsule(void *, void *, Op *);
s32 MapHtaHitCylinder(void *, void *, Op *);

s32 MapHtaHitArea(void *a, void *b, Op *c) {
    switch (c->type) {
    case 0:
        return MapHtaHitBox(a, b, c);
    case 1:
        return MapHtaHitCapsule(a, b, c);
    case 2:
        return MapHtaHitCylinder(a, b, c);
    case 3:
        return 1;
    }
}
