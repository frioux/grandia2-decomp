/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u8 pad[0x40];
    u8 *p;
} Obj;
void func_0028EB08(void *);
void _sceMpegDefaultStopDMA(Obj *arg0) {
    func_0028EB08(arg0->p + 0x4C);
}
