/* permuter best, score 55 (it may carry permuter constructs). */
#include "common.h"

u32 *func_00276B38(u64 *p, u32 spr, u32 addr, u32 irq, u32 id, u32 pce, u32 qwc) {
    int new_var;
    new_var = 31;
    *p = ((((((u64) spr) << 7) << 56) | (((u64) id) << 28)) | ((((u64) irq) << new_var) | (((u64) (addr & (~0xF))) << 32))) | (((u64) qwc) | (((u64) pce) << (new_var = 26)));
    return ((u32 *) p) + 4;
}
