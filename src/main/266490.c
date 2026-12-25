#include "common.h"

extern s32 D_008459C8;
extern s32 D_00BB8B00;
extern s32 D_00855780;
extern s32 D_008554F8;
extern s32 __th_get_pkt_light_e_idx(s32);
extern s32 __th_get_pkt_light_em_pt(s32);
extern s32 __th_get_pkt_light_ga_pt(void);

void func_00266490(s32 type) {
    D_008459C8 = type;
    D_00BB8B00 = 0;
    switch (type) {
    case 22:
    case 30:
        D_00855780 = __th_get_pkt_light_e_idx(type);
        break;
    case 24:
        D_008554F8 = __th_get_pkt_light_ga_pt();
        break;
    case 32:
    case 34:
        D_008554F8 = __th_get_pkt_light_em_pt(type);
        break;
    }
}
