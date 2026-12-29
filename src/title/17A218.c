#include "common.h"

extern s32 gCardPorts;

void CardClearPort(s32 arg0) {
    s32 (*new_var)(void *, s32, s32);
    void *temp_v1;
    temp_v1 = gCardPorts + (arg0 * 0x5C);
    *((s32 *) (((u8 *) temp_v1) + 8)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0xC)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0x10)) = 0;
    *((s16 *) (((u8 *) temp_v1) + 0)) = 0;
    *((s16 *) (((u8 *) temp_v1) + 2)) = 0;
    new_var = (s32 (*)(void *, s32, s32)) (*((s32 *) 0x10199C));
    *((s32 *) (((u8 *) temp_v1) + 0x50)) = 0;
    new_var(temp_v1 + 0x14, 0, 0x38);
}

char *CardErrorName(s32 code) {
    switch (code) {
    case 0:
        return STR_0018CBB0;
    case -1:
        return STR_0018CBB8;
    case -256:
        return STR_0018CBC0;
    case -127:
        return STR_0018CBD8;
    case -125:
        return STR_0018CBE8;
    case -255:
        return STR_0018CBF8;
        return STR_0018CC00;    /* never reached, but its text is in the file */
    case -253:
        return STR_0018CC08;
    case -252:
        return STR_0018CC18;
    case -251:
        return STR_0018CC28;
    case -250:
        return STR_0018CC38;
    case -249:
        return STR_0018CC48;
    case -248:
        return STR_0018CC58;
    case -247:
        return STR_0018CC68;
    case -245:
        return STR_0018CC80;
    case -240:
        return STR_0018CC90;
    default:
        return STR_0018CCA0;
    }
}
