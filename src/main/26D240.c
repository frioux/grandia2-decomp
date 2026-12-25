#include "common.h"

extern s32 __th_get_pkt_screen_idx();
extern s32 D_00845C68;

void func_0026D240(void) {
    D_00845C68 = __th_get_pkt_screen_idx();
}
