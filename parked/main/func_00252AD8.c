/* score 970: the slot and port registers are swapped; the fill of the answer is scheduled differently. */
#include "common.h"

typedef struct  {
    s32 type;
    s32 free;
    s32 format;
} CardState;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    CardState state;
    s32 last;
    s32 unk1C;
} Card;
typedef struct  {
    u8 unk0;
    u8 pad1[0x1F];
    u16 total;
    u16 max;
    u16 space;
    u16 maxSpace;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
} Info;
typedef struct  {
    s32 type;
    s32 free;
    s32 format;
    s32 cmd;
    s32 result;
} State;
extern Card mcPortStatus[];
extern s32 D_002E658C;
extern s32 sceMcGetInfo(s32, s32, s32 *, s32 *, s32 *);
extern s32 sceMcSync(s32, s32 *, s32 *);
extern s32 mcPortOfDrive(s32);
extern void mcSyncWait(void);
extern void mcNotifyComplete();
extern void *memset(void *, s32, u32);

inline static void Fill(Info *info, s32 free) {
    info->unk0 = 0;
    info->total = 0x3E7C;
    if (free >= 3) {
        info->space = (free - 2) * 2;
    } else {
        info->space = 0;
    }
    info->max = info->total;
    info->maxSpace = info->space;
    info->unk28 = 0;
    info->unk2A = 0;
    info->unk2C = 0x200;
    info->unk2E = 0;
    info->unk30 = 0x7D1;
    info->unk32 = 1;
    info->unk33 = 1;
    info->unk34 = 0;
    info->unk35 = 0;
    info->unk36 = 0;
    info->unk37 = 0;
}

s32 mcGetDiskInfo(s32 slot, Info *info) {
    State st;
    Card *card;
    s32 port;
    s32 changed;
    s32 r;
    s32 ret;
    if (D_002E658C == 0) {
        D_002E658C = 1;
        port = mcPortOfDrive(slot);
        changed = 0;
        memset(info, 0, 0x38);
        st.cmd = 1;
        st.type = mcPortStatus[port].state.type;
        st.free = mcPortStatus[port].state.free;
        st.format = mcPortStatus[port].state.format;
        if ((st.type != 2) || (mcPortStatus[port].unk8 != 0)) {
            mcPortStatus[port].unk8 = 0;
            mcSyncWait();
            while (1) {
                r = sceMcGetInfo(port, 0, &st.type, &st.free, &st.format);
                if (r == (-1)) {
                    D_002E658C = 0;
                    return -0xFF;
                }
                if (r == 0) {
                    break;
                }
                if (r > 0) {
                    D_002E658C = 0;
                    return -1;
                }
            }
            if (sceMcSync(0, &st.cmd, &st.result) == 1) {
                switch (st.result) {
                    case -2:
                    case -1:
                        changed = 1;
                    case 0:
                        if (mcPortStatus[port].state.type == 0) {
                        if (st.type == 2) {
                            changed = 1;
                        }
                    }
                        break;
                    default:
                        if (mcPortStatus[port].last == 2) {
                        if (st.type == 0) {
                            mcNotifyComplete(slot, 2, 0, 0);
                        }
                    }
                        break;
                }
                mcPortStatus[port].last = st.type;
                mcPortStatus[port].state.format = st.format;
                mcPortStatus[port].state.free = st.free;
                mcPortStatus[port].state.type = st.type;
                if (st.type == 2) {
                    mcNotifyComplete(slot, 0x12, 0x41, 0, port);
                }
                if (changed) {
                    if (st.format != 0) {
                        mcNotifyComplete(slot, 0x12, 0x41, 0);
                        mcNotifyComplete(slot, 1, 0, 0);
                    } else {
                        mcNotifyComplete(slot, 0x12, 0x41, 0);
                        mcNotifyComplete(slot, 1, -0xFD, 0);
                    }
                }
            }
        }
        ret = -0xFF;
        if (st.cmd == 1) {
            if (st.type == 2) {
                ret = -0xFF;
                do {
                }
                while (0);
                Fill(info, st.free);
                do {
                }
                while (0);
                if (st.type == 2) {
                    ret = (st.format != 0) ? (0) : (-0xFD);
                }
            }
        }
        D_002E658C = 0;
        return ret;
    }
    port = mcPortOfDrive(slot);
    memset(info, 0, 0x38);
    {
        s32 free = mcPortStatus[port].state.free;
        s32 format = mcPortStatus[port].state.format;
        s32 type = mcPortStatus[port].state.type;
        if (type == 2) {
            Fill(info, free);
            return (format != 0) ? (0) : (-0xFD);
        }
    }
    return -0xFF;
}
