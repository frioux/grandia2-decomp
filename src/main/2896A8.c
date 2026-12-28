#include "common.h"

typedef struct {
    u8 pad[0x40];
    u8 *p;
} Obj;
void func_0028EB08(void *);
void func_002896A8(Obj *arg0) {
    func_0028EB08(arg0->p + 0x4C);
}
