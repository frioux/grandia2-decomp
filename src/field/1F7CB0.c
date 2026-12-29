#include "common.h"

// score 30 from src/field/5F8488.c:FldMoveCmdGlobalAdd32 ratio 1.0
// syms FldMoveCmdGlobalCancelKind=1F6A20 FldMoveCmdAlloc=1F6940 FldMoveCmdGlobalAppend=1F6AF8

struct FldMoveCmd;
struct FldMoveCmd *FldMoveCmdAlloc(void);
s16 FldMoveCmdGlobalAdd32(f32 *, f32, f32);
void FldMoveCmdGlobalAppend(struct FldMoveCmd *);
s32 FldMoveCmdGlobalCancelKind(s32, s32);

struct FldMoveCmd;

typedef struct FldMoveCmdMove {
    f32 pos[3];
    f32 speed;
    f32 speed2;
} FldMoveCmdMove;

typedef struct FldMoveCmdK4 {
    s32 a;
    s32 b;
    f32 c;
    f32 d;
    s16 e;
} FldMoveCmdK4;

typedef struct FldMoveCmd {
    s16 id;
    s8 kind;
    s8 type;
    s8 state;
    u8 flags;
    s16 unk6;
    u8 pad8[4];
    union {
        FldMoveCmdMove move;
        struct {
            s32 a;
            s32 b;
            s16 c;
            s16 d;
        } i;
        struct {
            s32 a;
            f32 b;
            s16 c;
            s16 d;
        } f;
        FldMoveCmdK4 k4;
    } u;
    u8 pad28[8];
    struct FldMoveCmd *next;
    u8 pad34[0xC];
} FldMoveCmd;
s16 FldMoveCmdGlobalAdd32(f32 *v, f32 f1, f32 f2) {
    FldMoveCmd *n;
    FldMoveCmdMove *p;

    if (v[0] == 0.0f && v[1] == 0.0f && v[2] == 0.0f) {
        FldMoveCmdGlobalCancelKind(3, 2);
        return 0;
    }
    n = FldMoveCmdAlloc();
    n->kind = 3;
    n->type = 2;
    n->state = 0;
    n->flags = 0;
    n->unk6 = 0;
    p = &n->u.move;
    n->u.move.pos[0] = *v++;
    n->u.move.pos[1] = v[0];
    n->u.move.pos[2] = v[1];
    p->speed = f1;
    p->speed2 = f2;
    FldMoveCmdGlobalAppend(n);
    return n->id;
}
