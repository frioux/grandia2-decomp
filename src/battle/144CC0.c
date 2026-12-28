#include "common.h"
#include "slots.h"

/* Reads an entry of an open archive over several calls: returns the buffer
 * once it is in, else 0. A buffer of 0 allocates one. */
extern void *btlReadFile; /* the stream, while a read runs */
extern void *btlReadBuffer;
extern s32 D_00161884;
extern s32 D_00170428; /* sectors */
extern s32 D_00170448; /* calls to wait before trying again */
extern void func_00144880(void);
extern void *func_0010F410(s32 size);

void *ArchiveReadAsync(s32 archive, s32 entry, void *buffer) {
    s32 status;

    if (D_00161884 >= 0) {
        if (btlReadFile == 0) {
            btlReadFile = (*(void *(**)(s32, s32))func_00252480Slot)(archive, entry);
            D_00170428 = 0;
        } else if (D_00170428 <= 0) {
            D_00170428 = func_00251FD8(btlReadFile);
            if (D_00170428 > 0) {
                if (buffer == 0) {
                    buffer = btlReadBuffer = func_0010F410(D_00170428 << 11);
                }
                func_00252610(btlReadFile, D_00170428, buffer);
            }
        } else if (D_00170448 > 0) {
            D_00170448--;
            return 0;
        } else {
            status = func_00252010(btlReadFile);
            if (buffer == 0) {
                buffer = btlReadBuffer;
            }
            if (status != 2) {
                if (status == 3) {
                    func_00251F70(btlReadFile);
                    btlReadFile = 0;
                    return buffer;
                }
                func_00144880();
                if (D_00161884 >= 0) {
                    func_00252610(btlReadFile, D_00170428, buffer);
                    D_00170448 = 10;
                }
            }
        }
    }
    return 0;
}
