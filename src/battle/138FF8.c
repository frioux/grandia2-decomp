#include "common.h"

typedef struct {
    u8 unk0[0x48];
    s32 kind;
    u8 unk4C[0x208];
} Unk161B18;

extern Unk161B18 D_00161B18[];
extern s32 D_00165648;
extern u8 D_001700A0[];
extern u8 D_001701C0[];
extern void func_00137500(void);
extern void func_00136E70(void);
extern void func_00136590(void *list);
extern void func_00138128(void);
extern void func_00138428(void);
extern void func_00138830(void);
extern void func_00138B98(void);

void func_00138FF8(void) {
    s32 i;

    func_00137500();
    i = D_00165648;
    if (i == 12 || D_00161B18[i].kind != 0x81) {
        func_00136E70();
    }
    func_00136590(D_001700A0);
    func_00136590(D_001701C0);
    func_00138128();
    func_00138428();
    func_00138830();
    func_00138B98();
}
