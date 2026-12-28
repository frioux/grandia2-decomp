/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _iDisableDmac(void);
void func_002A57C0(void) {
    _iDisableDmac();
    __asm__ volatile("sync");
}
void _iSetAlarm(u16);
void iSetAlarm(u16 time) {
    _iSetAlarm(time);
    __asm__ volatile("sync");
}
