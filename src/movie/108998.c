#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 id;
    u8 pad9[0x14 - 9];
} Movie;

extern Movie D_0010B280[];
extern s32 D_0010CB88;
extern u8 D_0010CB9A;

void func_00108998(void) {
    njSetVSyncFunction(0);
    func_00254E88(0, 0);
    if (D_0010B280[D_0010CB88].id == D_0010CB9A) {
        IpPanelUpdate();
    } else {
        IpPanelUpdate();
    }
    func_00258FB8();
}
