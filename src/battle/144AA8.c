#include "common.h"

extern void *D_00161870;
extern s32 D_00161884;
extern void func_00144880(void);
extern void func_00144888(void);
extern void *func_0010F410(s32 size);

void *ArchiveRead(s32 archive, s32 entry, void *buffer) {
    s32 sectors;
    s32 status;
    D_00161870 = 0;
    do {
        func_00144880();
        if (D_00161884 < 0) {
            return 0;
        }
        D_00161870 = (*((void *(**)(s32, s32)) 0x100038))(archive, entry);
    }
    while (D_00161870 == 0);
    sectors = (*((s32 (**)(void *)) 0x100018))(D_00161870);
    if (sectors <= 0) {
        (*((void (**)(void *)) 0x100004))(D_00161870);
        D_00161870 = 0;
    } else {
        if (buffer == 0) {
            buffer = func_0010F410(sectors << 11);
        }
        (*((void (**)(void *, s32, void *)) 0x10003C))(D_00161870, sectors, buffer);
        do {
            status = (*((s32 (**)(void *)) 0x100028))(D_00161870);
            func_00144888();
            if (D_00161884 < 0) {
                return 0;
            }
            if (status != 2) {
                if (status == 3) {
                    break;
                }
                func_00144880();
                if (D_00161884 < 0) {
                    return 0;
                }
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void)) 0x100AB0))();
                (*((void (**)(void *, s32, void *)) 0x10003C))(D_00161870, sectors, buffer);
            }
        }
        while (status != 3);
        (*((void (**)(void *)) 0x100004))(D_00161870);
        D_00161870 = 0;
        /* no-op pair: only its effect on register allocation matches the disc */
        buffer++;
        buffer--;
    }
    return buffer;
}
