/* Parked: score about 1000 to 1300. Effect texture lists; the copy loop is shaped differently. */
#include "common.h"
#include "battle.h"

extern s32 D_00161800;
extern void *D_00161878;
typedef struct {
    u8 pad0[0xB8];
    s32 *main;
    s32 *lists[64];
} Given131490;

extern Given131490 *D_00161804;
extern s32 *D_0016F558;
extern s32 *D_0016F560[64];
extern s32 ArchiveRead(s32, s32, void *);
extern void *PackEntry(void *, s32);
extern u32 *func_0010F748(void *);
extern void func_0010F878(void *, u32 *);

/* Loads the texture lists the effects use, or takes them from the caller. */
void func_00131490(void) {
    void *entry;
    u32 *list;
    u32 *shared;
    s32 i;

    if (D_00161800 == 0) {
        if (ArchiveRead(2, 0xE, D_00161878) == 0) {
            return;
        }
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
    } else {
        D_0016F558 = D_00161804->main;
        for (i = 0; i < 0x40; i++) {
            D_0016F560[i] = D_00161804->lists[i];
            if (D_00161804->lists[i] == 0) {
                D_0016F560[i] = D_00161804->lists[1];
            }
            *D_0016F560[i] &= 0xFFFFFFF8;
        }
    }
}
