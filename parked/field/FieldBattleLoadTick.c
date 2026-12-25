/* near (score 430): the disc keeps the step in s1 and the high half of the
 * address in s0, ours the other way round. */
#include "field_read.h"
#include "field_heap.h"

extern s32 D_0023944C; /* the load's step */
extern u8 *gBattleParams;
extern s32 D_0023A238;
extern s32 D_002471D8;
extern s32 D_002471DC;
extern s32 D_002471E4;

extern s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 id);
extern s32 FieldReadSectors(s32 id);
extern void *FieldReadData(s32 id);
extern void FieldReadFree(s32 id);
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);

void FieldBattleLoadTick(void) {
//{
    s32 step = D_0023944C;
//|
    register s32 step = D_0023944C;
//|
    s32 step;

    step = D_0023944C;
//}

    if (step == 0) {
        s32 state = (*(s32 (**)(s32)) 0x10035C)(D_002471DC);

        if (state == 1) {
//{
            D_0023944C = state;
//|
            D_0023944C = 1;
//|
            D_0023944C++;
//}
            (*(void (**)(s32)) 0x100308)(D_002471DC);
        } else if (state != 2) {
            (*(void (**)(s32, s32, s32)) 0x10039C)(D_002471DC, D_002471E4, 0x108000);
        }
    } else if (step == 1) {
        s32 file = *(s32 *) (gBattleParams + 0x1DC);

//{
        D_002471D8 = FieldReadStart(7, file ? file : step, FieldHeapAlloc);
//|
        D_002471D8 = FieldReadStart(7, file ? file : 1, FieldHeapAlloc);
//}
        D_0023944C++;
    } else if (step == 2) {
        if (FieldReadState(D_002471D8) == 2) {
            s32 sectors = FieldReadSectors(D_002471D8);
            void *data = FieldReadData(D_002471D8);

            (*(void (**)(s32, void *, u32)) 0x1007C0)(D_0023A238, data, (u32) (sectors << 11) >> 5);
            FieldHeapFree(data);
            FieldReadFree(D_002471D8);
            D_0023944C++;
        }
    }
}
