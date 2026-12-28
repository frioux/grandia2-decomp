/* score 145 */
#include "common.h"

typedef struct PtclBtlDust {
    f32 unk0;
    f32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    u8 pad2C[4];
} PtclBtlDust;
extern PtclBtlDust D_0016D958[128];
extern void *D_0016E958[32];
struct PtclBtlDust;
void func_0012CCA0(struct PtclBtlDust *);
void func_0012CC70(f32 *);
void func_0012CD08(s32);
void func_0012CE48(s32);
void func_0012C918(void);
void func_0012C918(void) {
    s32 i;
    s32 **pp;
    PtclBtlDust *p;
    s32 j;

    pp = D_0016E958;
    for (i = 0; i < 32; i++) {
        if (*pp != ((void *)0)) {
            switch (**pp) {
            case 0x80:
                func_0012CD08(i);
                break;
            case 0x83:
                func_0012CE48(i);
                break;
            }
        }
        pp++;
    }
    p = D_0016D958;
    for (j = 0; j < 128; j++) {
        if (!(p->unk0 <= 0.0f) && p->unkC > 0) {
            switch (p->unkC) {
            case 1:
                func_0012CC70(p);
                break;
            case 2:
                func_0012CCA0(p);
                break;
            }
        }
        p++;
    }
}
