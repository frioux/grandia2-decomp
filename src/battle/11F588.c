#include "common.h"

typedef struct {
    u32 flags;
    u8 pad4[0x28];
    u32 *unk2C;
} Unk10F748;

extern void *PackEntry(void *, s32);
extern Unk10F748 *func_0010F748(void **);
extern void func_0010F878(void *, Unk10F748 *);
extern Unk10F748 *D_0016D4D8[], *D_0016D4DC, *D_0016D4E0, *D_0016D4E4;

void func_0011F588(void *pack) {
    void *data;
    Unk10F748 *p;
    data = PackEntry(pack, 3);
    D_0016D4DC = func_0010F748(&data);
    D_0016D4D8[0] = (p = func_0010F748(&data));
    p->flags &= ~7;
    *p->unk2C &= ~7;
    data = PackEntry(pack, 4);
    D_0016D4E4 = func_0010F748(&data);
    D_0016D4E0 = (p = func_0010F748(&data));
    p->flags &= ~7;
    func_0010F878(pack, D_0016D4DC);
    func_0010F878(pack, D_0016D4E4);
}
