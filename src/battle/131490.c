#include "common.h"

extern s32 btlStartMode;
extern void *D_00161878;

typedef struct  {
    u8 pad0[0xB8];
    s32 *main;
    s32 *lists[64];
} Given131490;
extern Given131490 *D_00161804[];
extern s32 *D_0016F558;
extern u32 *D_0016F560[64];
extern s32 ArchiveRead(s32, s32, void *);
extern void *PackEntry(void *, s32);
extern u32 *func_0010F748();
extern void func_0010F878(void *, u32 *);

/* Loads the effect textures (archive 2, file 14), or takes the copies already in memory. */
void EffectTexturesLoad(void) {
    void *entry;
    u32 *list;
    u32 *shared;
    s32 i;
    s32 j;
    if (btlStartMode == 0) {
        if (ArchiveRead(2, 0xE, D_00161878) != 0) {
            entry = PackEntry(D_00161878, 1);
            D_0016F558 = (s32 *)func_0010F748(&entry);
            shared = func_0010F748(&entry);
            D_0016F560[0] = (s32 *)shared;
            *shared &= 0xFFFFFFF8;
            for (i = 1; i < 0x40; i++) {
                entry = PackEntry(D_00161878, i);
                if (entry != D_00161878) {
                    list = func_0010F748(&entry);
                    D_0016F560[i] = (s32 *)list;
                    *list &= 0xFFFFFFF8;
                } else {
                    D_0016F560[i] = D_0016F560[0];
                }
            }
            func_0010F878(D_00161878, (u32 *)D_0016F558);
        }
    } else {
        D_0016F558 = D_00161804[0]->main;
        for (j = 0; j < 0x40; j++) {
            D_0016F560[j] = D_00161804[0]->lists[j];
            if (D_00161804[0]->lists[j] == 0) {
                D_0016F560[j] = D_00161804[0]->lists[1];
            }
            *D_0016F560[j] &= 0xFFFFFFF8;
        }
    }
}
