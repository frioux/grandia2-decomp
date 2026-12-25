/* near: the disc keeps the high half of 0x2471D8/DC in saved registers and has a
 * frame 16 bytes larger. */
#include "field_read.h"
#include "field_heap.h"

extern s32 D_0023944C; /* the load's step */
extern u8 *D_00239444;
extern s32 D_0023A238;

extern s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 id);
extern s32 FieldReadSectors(s32 id);
extern void *FieldReadData(s32 id);
extern void FieldReadFree(s32 id);
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);

void func_001FB228(void) {
    s32 step = D_0023944C;

    if (step == 0) {
        s32 state = (*(s32 (**)(s32)) 0x10035C)(*(s32 *) 0x2471DC);

        if (state == 1) {
            D_0023944C = state;
            (*(void (**)(s32)) 0x100308)(*(s32 *) 0x2471DC);
        } else if (state != 2) {
            (*(void (**)(s32, s32, s32)) 0x10039C)(*(s32 *) 0x2471DC, *(s32 *) 0x2471E4, 0x108000);
        }
    } else if (step == 1) {
        s32 file = *(s32 *) (D_00239444 + 0x1DC);

        *(s32 *) 0x2471D8 = FieldReadStart(7, file ? file : step, FieldHeapAlloc);
        D_0023944C++;
    } else if (step == 2) {
        if (FieldReadState(*(s32 *) 0x2471D8) == 2) {
            s32 sectors = FieldReadSectors(*(s32 *) 0x2471D8);
            void *data = FieldReadData(*(s32 *) 0x2471D8);

            (*(void (**)(s32, void *, u32)) 0x1007C0)(D_0023A238, data, (u32) (sectors << 11) >> 5);
            FieldHeapFree(data);
            FieldReadFree(*(s32 *) 0x2471D8);
            D_0023944C++;
        }
    }
}
