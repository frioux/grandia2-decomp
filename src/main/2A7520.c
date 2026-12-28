#include "common.h"

typedef struct {
    u8 data[0x40];
} E;
typedef struct {
    u8 pad[0x1C];
    E *items;
    s32 count;
} T;
E *func_002A74F0(T *, s32);
E *func_002A7520(T *arg0, s32 arg1) {
    if (arg1 < 0 || arg1 >= arg0->count) {
        return func_002A74F0(arg0, arg1);
    }
    return &arg0->items[arg1];
}
