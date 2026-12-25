/* PARKED: about 75-77%, same size. Loop registers differ (disc walks the text in a3 and keeps the line start in a0; the increment of the pointer is separate from the load), and name+length is added after the sysMemcpy call with the operands the other way round. Behaviour believed right. */
#include "common.h"
#include "field_msg.h"

u8 *MsgFind(u16 id);
u8 *func_001932F0(u8 *script);

s32 MsgNameCopy(s32 face, char *name) {
    s32 count = 0;
    s32 line = 0;
    s32 length;
    u8 *script;
    u8 *start;
    u32 code;
    u8 ch;

    if (func_00192360(0x8F9) != 0) {
        script = MsgFind(0x1101);
    } else {
        script = MsgFind(0x1100);
    }
    if (script != (u8 *)-1) {
        gWin.flags &= ~WIN_PAGE_DONE;
        start = func_001932F0(script);
        if (*start < 3) {
            name[0] = 0;
            return 0;
        }
        start += 2;
        length = 1;
        script = start;
        while (1) {
            code = *script;
            if (line == face) {
                if (code >= 0x20) {
                    count++;
                }
            }
            ch = code;
            if (ch == 0x1F) {
                if (line == face) {
                    line++;
                    break;
                }
                line++;
                start = script + 1;
                length = 1;
            }
            script++;
            if (ch == 0x17) {
                if (*script++ == 0) {
                    break;
                }
            }
            length++;
        }
        length--;
        sysMemcpy(name, start, length);
        length = (s32)&name[length];
        *(char *)length = 0;
    } else {
        name[0] = 0;
    }
    return count;
}
