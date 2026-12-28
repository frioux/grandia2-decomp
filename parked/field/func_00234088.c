/* score 20 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    u32 tag;
    u32 size;
    u32 data;
} S234188;
extern void func_00233A88(u32);
extern void func_00233D00(void *);

s32 func_00234088(u8 *p, s32 size) {
    u8 *end = p + size;
    void *buf;
    void **new_var;
    while ((p < end) && (((S234188 *) p)->tag != 0)) {
        buf = p;
        if (((S234188 *) buf)->tag == 0x58494247) {
            func_00233D00(p);
            func_00233A88(((S234188 *) p)->data);
        }
        new_var = &buf;
        if (((S234188 *) p)->tag == 0x4332364C) {
            buf = (void *) (*((s32 (**)(s32)) 0x1017A8))(((S234188 *) p)->data);
            (*((void (**)(void *, u8 *)) 0x103E30))(*new_var, p + 0xC);
            func_00233A88(((S234188 *) (*new_var))->data);
            func_00233D00(*new_var);
            (*((void (**)(void *)) 0x101798))(*new_var);
        }
        p = (p + ((S234188 *) p)->size) + 8;
    }
    return 1;
}
