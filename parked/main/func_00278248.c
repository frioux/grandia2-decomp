/* score 40, 8 rows differ: register allocation or operands only. */
#include "common.h"

typedef struct {
    u8 pad[0x180004];
    s32 left;
} B;

void func_00278248(B *b, s32 n) {
    s32 take = b->left;
    s32 have = take;

    if (n < take) {
        take = n;
    }
    b->left = have - take;
}
