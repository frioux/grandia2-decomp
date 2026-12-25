#include "common.h"
#include "battle.h"

extern void func_00298828(s64 *, void *);

typedef struct {
    s32 a;
    s32 sign;
    s32 pad[6];
} Num160A98;
extern void func_002986F8(void *);
typedef struct {
    s32 a, b, c;
    s32 pad;
    s64 d;
} Args160AD0;

void func_00299330(s64 value) {
    s64 in = value;
    Num160A98 n;

    func_00298828(&in, &n);
    n.sign = n.sign == 0;
    func_002986F8(&n);
}
