#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 value;
    u8 pad28[0xC];
    s32 result;
} Op001D76C8;


s32 ChrTenantOpNop(void *arg0, Op001D76C8 *op) {
    op->result = op->value * 360.0 / 65536.0;
    return 0;
}
