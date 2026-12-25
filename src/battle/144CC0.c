#include "common.h"

/* Reads an entry of an open archive over several calls: returns the buffer
 * once it is in, else 0. A buffer of 0 allocates one. */
extern void *D_00161870; /* the stream, while a read runs */
extern void *D_00161874;
extern s32 D_00161884;
extern s32 D_00170428; /* sectors */
extern s32 D_00170448; /* calls to wait before trying again */
extern void func_00144880(void);
extern void *func_0010F410(s32 size);

void *ArchiveReadAsync(s32 archive, s32 entry, void *buffer) {
    s32 status;

    if (D_00161884 >= 0) {
        if (D_00161870 == 0) {
            D_00161870 = (*(void *(**)(s32, s32))0x100038)(archive, entry);
            D_00170428 = 0;
        } else if (D_00170428 <= 0) {
            D_00170428 = (*(s32 (**)(void *))0x100018)(D_00161870);
            if (D_00170428 > 0) {
                if (buffer == 0) {
                    buffer = D_00161874 = func_0010F410(D_00170428 << 11);
                }
                (*(void (**)(void *, s32, void *))0x10003C)(D_00161870, D_00170428, buffer);
            }
        } else if (D_00170448 > 0) {
            D_00170448--;
            return 0;
        } else {
            status = (*(s32 (**)(void *))0x100028)(D_00161870);
            if (buffer == 0) {
                buffer = D_00161874;
            }
            if (status != 2) {
                if (status == 3) {
                    (*(void (**)(void *))0x100004)(D_00161870);
                    D_00161870 = 0;
                    return buffer;
                }
                func_00144880();
                if (D_00161884 >= 0) {
                    (*(void (**)(void *, s32, void *))0x10003C)(D_00161870, D_00170428, buffer);
                    D_00170448 = 10;
                }
            }
        }
    }
    return 0;
}
