#include "common.h"

/* The map change: docs/map-loading.md. */

extern s32 MsgMapReset(void); /* the result is not used */
extern s32 func_001FD7D8(s32);
extern s32 func_001FF450(s32);
extern void func_0019C9F8(void);
extern void func_0019CB00(s32);
extern void func_001C6040(void);
extern void func_001CBC70(void);
extern void func_001D3CF8(void);
extern void func_001D3D40(void);
extern void func_001D3DE0(s32);
extern void func_001D5458(void);
extern void func_001DB810(void);
extern void func_001DBF68(void);
extern void func_001F3B18(void);
extern void func_001F7658(void);
extern void func_001FCF30(void);
extern void func_001FF168(void);
extern void func_001FFD98(void);
extern void func_00204238(void);
extern void func_00207478(void);
extern void func_00207558(s32);
extern void func_002076E8(void);
extern void func_00207720(void);
extern void func_0020B7F8(void);
extern void func_0020DB90(void);
extern void func_0020DBD0(void);
extern void func_0021E7F8(void);
extern void func_00225AC0(void);
extern void func_00228760(void);
extern void func_00233A28(void);
extern void func_00233AB0(void);
extern s32 D_0023A3A4;
extern s32 gFieldAreaChanged;
extern s32 gFieldEntry;
extern s32 gFieldLoadStep;
extern s32 gFieldMap;
extern s32 gFieldMapReload;
extern s32 gFieldMapRequest;

/* Asks for a change to `map`, entering at `entry`. The maps' files are read
   only when the number differs. */
s32 FieldMapRequest(s32 map, s32 entry) {
    gFieldMapReload = 0;
    if (map != gFieldMap) {
        if (func_001FD7D8(map) == 0) {
            return 0;
        }
        gFieldMapReload = 1;
    }
    gFieldMapRequest = map;
    gFieldEntry = entry;
    if ((map & 0xF000) == 0x1000) {
        func_00207558(5);
    } else {
        func_00207558(1);
    }
    if ((map & 0xFF00) != (gFieldMap & 0xFF00)) {
        gFieldAreaChanged = 1;
    }
    return 0;
}

/* Tears the current map down, before FieldMapLoadTick reads the next one. */
s32 FieldMapUnload(void) {
    if (func_001FD7D8(gFieldMapRequest) == 0) {
        return 0;
    }
    func_00207478();
    func_00204238();
    func_001DB810();
    func_001DBF68();
    func_0021E7F8();
    func_0019C9F8();
    func_001D3DE0(0);
    func_001D5458();
    func_001CBC70();
    func_001F7658();
    func_00228760();
    func_0020DB90();
    func_001D3CF8();
    func_001F3B18();
    func_00225AC0();
    if (gFieldMapReload == 0) {
        return 0;
    }
    func_001FCF30();
    func_0020B7F8();
    func_0020DBD0();
    func_001D3D40();
    func_00233AB0();
    func_00233A28();
    func_001FF168();
    return 0;
}

/* One frame of loading; 1 when gFieldMap has become the requested map. */
s32 FieldMapLoadTick(void) {
    switch (gFieldLoadStep) {
    case 0:
        if ((gFieldMap & 0xF000) == 0x1000) {
            func_001C6040();
        }
        gFieldLoadStep++;
    case 1:
        if (gFieldMapReload != 0) {
            if (func_001FF450(gFieldMapRequest) != 0) {
                gFieldLoadStep++;
            }
            return 0;
        }
        func_001FFD98();
        gFieldLoadStep++;
    case 2:
        if (gFieldMapReload != 0) {
            gFieldMapReload = 0;
        }
        if (gFieldAreaChanged != 0) {
            func_0019CB00(gFieldMapRequest & 0xFF00);
            gFieldAreaChanged = 0;
            if (!(D_0023A3A4 & 1)) {
                func_00207720();
                func_002076E8();
            }
        }
        gFieldLoadStep++;
        return 0;
    case 3:
        MsgMapReset();
//P
        gFieldLoadStep = 0;
        gFieldMap = gFieldMapRequest;
//E
        return 1;
    }
}
