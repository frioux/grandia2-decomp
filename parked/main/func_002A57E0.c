/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 120 */
#include "common.h"

void func_002A4840(void);
void func_002A57E0(void) {
    func_002A4840();
    __asm__ volatile("sync.l");
}
