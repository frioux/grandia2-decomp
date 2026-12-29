#include "common.h"
#include "field_msg.h"

u8 *EvtScnrFind(u16 id);
u8 *MsgSkipLeadOps(u8 *script);

/* Copies name `face`, a line of the map's name message, to `name`; returns the
 * number of characters in it. */
s32 MsgNameCopy(s32 face, char *name) {
    s32 line = 0;
    s32 count = 0;
    s32 length;
    u8 *script;
    u8 *p;
    u32 code;
    if (EvtScnrFlagGet(0x8F9) != 0) {
        script = EvtScnrFind(0x1101);
    } else {
        script = EvtScnrFind(0x1100);
    }
    if (script != (u8 *)-1) {
        gWin.flags &= ~WIN_PAGE_DONE;
        script = MsgSkipLeadOps(script);
        if (*script < 3) {
            name[0] = 0;
            return 0;
        }
        script += 2;
        length = 1;
        p = script;
        while (1) {
            code = *p;
            if (line == face) {
                if (code >= 0x20) {
                    code = *p; /* read twice, as the disc has it */
                    count++;
                }
            }
            if ((u8)code == 0x1F) {
                if (line == face) {
                    line++;
                    break;
                }
                line++;
                length = 1;
                script = p + 1;
            }
            p++;
            if ((u8)code == 0x17) {
                if (*p++ == 0) {
                    break;
                }
            }
            length++;
        }
        {
            u32 size = length - 1;

            sysMemcpy(name, script, size);
            name[size] = 0;
        }
    } else {
        name[0] = 0;
    }
    return count;
}
