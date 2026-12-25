/* PARKED at score 390 of 300 bytes (the empty loops emit nothing and help). Register allocation: out/boxed swapped (s3/s2), and the tail computes length before start + 4. */
#include "common.h"
#include "field_msg.h"

u8 *MsgFind(u16 id);
u8 *func_001932F0(u8 *script);

s32 MsgTextCopy(u16 id, char *out, s32 boxed) {
    s32 count = 0;
    s32 length;
    u8 *message;
    u8 *script;
    u8 *start;
    u8 code;

    message = MsgFind(id);
    if (message != (u8 *)-1) {
        gWin.flags &= ~WIN_PAGE_DONE;
        script = func_001932F0(message);
        if (*script < 3) {
            out[0] = 0;
            return 0;
        }
        start = script;
        length = 0;
        while (1) {
            code = *script;
            do {
            } while (0);
            length++;
            if (code >= 0x20) {
                count++;
            }
            script++;
            if (code == 0x17) {
                if (boxed == 0) {
                    if (*script++ == 0) {
                        break;
                    }
                } else {
                    if (*script == 0) {
                        break;
                    }
                    if (*script == 0x80) {
                        script += 2;
                    } else {
                        script++;
                    }
                }
            }
        }
        if (count > 0) {
            length--;
            do {
                if (boxed == 0) {
                    length--;
                }
            } while (0);
            sysMemcpy(out, start + 4, length - 1);
            out[length - 1] = 0;
        } else {
            out[0] = 0;
        }
    } else {
        out[0] = 0;
    }
    return count;
}
