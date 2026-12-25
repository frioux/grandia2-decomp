#include "common.h"

/* the main executable's table of functions for overlays, at 0x100000 */
#define TABLE_00100AB0 (*(void (**)(void))0x100AB0)

void func_00179ED8(void) {
    TABLE_00100AB0();
}
