/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void Exit();

void sysCrtExit(void) {
    Exit(0);
}
