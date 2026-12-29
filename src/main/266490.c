#include "common.h"

extern s32 thCnkDrawType;
extern s32 thShapeNodeIndex;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern s32 __th_get_pkt_light_e_idx(s32);
extern s32 __th_get_pkt_light_em_pt(s32);
extern s32 __th_get_pkt_light_ga_pt(void);
extern void njMultiMatrix(void *, void *);
extern void thMtxCopy(void *, void *);

void thCnkLightSet(s32 type) {
    thCnkDrawType = type;
    thShapeNodeIndex = 0;
    switch (type) {
    case 22:
    case 30:
        thCurrentEasyLightPacket = __th_get_pkt_light_e_idx(type);
        break;
    case 24:
        thCurrentLightPacket = __th_get_pkt_light_ga_pt();
        break;
    case 32:
    case 34:
        thCurrentLightPacket = __th_get_pkt_light_em_pt(type);
        break;
    }
}

void thMtxMultiplyRev(void *arg0, void *arg1) {
    u8 sp[64];
    thMtxCopy(sp, arg0);
    njMultiMatrix(arg1, sp);
    thMtxCopy(arg0, arg1);
}
