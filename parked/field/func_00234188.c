/* score 20 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    u32 tag;
    u32 size;
    u32 data;
} S234188;
extern void func_00233D00(void *);

s32 func_00234188(u8 *p, s32 size) {
    S234188 *new_var;
    u8 *end = p + size;
    void *buf;
    int new_var2;
    while ((p < end) && (((S234188 *) p)->tag != 0)) {
        if (p) {
            new_var = (S234188 *) p;
        } else {
            new_var = (S234188 *) p;
        }
        if (new_var->tag == 0x58494247) {
            func_00233D00(p);
        }
        if (((S234188 *) p)->tag == 0x4332364C) {
            buf = (void *) (*((s32 (**)(s32)) 0x1017A8))(((S234188 *) p)->data);
            new_var2 = 0x101798;
            (*((void (**)(void *, u8 *)) 0x103E30))(buf, p + 0xC);
            func_00233D00(buf);
            (*((void (**)(void *)) new_var2))(buf);
        }
        p = (p + ((S234188 *) p)->size) + 8;
    }
    return 1;
}
