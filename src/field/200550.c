#include "field_map.h"

/* a section of the header, `ofs` bytes from its start */
#define PTR(ofs) ((void *) ((u8 *) gFieldMapData + (ofs)))

extern MapHeader *gFieldMapData;
extern void *D_00239548;
extern void *D_00239550;
extern void *D_00239554;
extern void *D_00239558;
extern void *D_0023955C;
extern void *D_00239560;
extern void *D_00239564;
extern void *D_00239568;
extern void *D_00239570;
extern void *D_00239574;
extern s16 *D_00239578;
extern void *D_00239584;
extern void *fldPathTable;
extern void *fldPathNodeData;
extern void *D_00239544;
extern s32 fldPathCount;
extern s32 D_00239528;
extern s32 gFieldMapVersion;
extern void *gShopData;
extern void *D_0023A394;
extern s32 D_0023A39C;

extern void MapModelPlace(void *, s32);
extern void MapEntranceSetCount(s32);
extern void MapEntranceLoad(void *, s32);
extern void ChrTenantAreaAlloc(s32);
extern void ChrTenantAreaLoad(void *, s32);
extern void ChrTenantTrackAlloc(s32);
extern void ChrTenantTrackLoad(void *, s32);
extern void ChrTenantAlloc(s32);
extern void ChrTenantSetupAll(void *, s32);
extern void FldPointLightLoad(void *, s32);
extern void OccAlloc(s32);
extern void OccConvertRecords(void *, s32);
extern void OccsAlloc(s32);
extern void OccsLoad(void *, s32);
extern void EvtAreaAlloc(s32);
extern void EvtAreaLoad(void *, s32);
extern void MapWallBuildChains(void *, void *, s32);
extern void MapWallBuildCylinders(void *, s32);
extern void MsgSetMapData(void *);
extern void CamScrSetTable(void *);
extern void FldTreasurePlace(void *, s32);
extern void FldSndEmitterLoad(void *, s32);
extern void ParticleEmitterAlloc(s32);
extern void func_00203AD8(void *, s32);
extern void ParticleAlloc(s32);
extern void func_00203E88(void *, s32);
extern void FieldCamSetZoomMode(s32);
extern void FldCamConfigLoad(void *);

void FieldMapSetup(void) {
    s32 n;

    n = gFieldMapData->count18;
    D_00239548 = PTR(gFieldMapData->ofs1C);
    MapModelPlace(D_00239548, n);

    n = gFieldMapData->count08;
    MapEntranceSetCount(n);
    D_00239550 = PTR(gFieldMapData->ofs0C);
    MapEntranceLoad(D_00239550, n);

    n = gFieldMapData->count38;
    ChrTenantAreaAlloc(n);
    D_00239560 = PTR(gFieldMapData->ofs3C);
    ChrTenantAreaLoad(D_00239560, n);

    n = gFieldMapData->count40;
    ChrTenantTrackAlloc(n);
    D_00239564 = PTR(gFieldMapData->ofs44);
    ChrTenantTrackLoad(D_00239564, n);

    n = gFieldMapData->count48;
    ChrTenantAlloc(n);
    if (n > 0) {
        D_00239568 = PTR(gFieldMapData->ofs4C);
        ChrTenantSetupAll(D_00239568, n);
    }

    if (gFieldMapData->ofs74 != 0) {
        FldPointLightLoad(PTR(gFieldMapData->ofs74), gFieldMapData->count70);
    } else {
        FldPointLightLoad(NULL, 0);
    }

    n = gFieldMapData->count28;
    OccAlloc(n);
    D_00239554 = PTR(gFieldMapData->ofs2C);
    OccConvertRecords(D_00239554, n);

    n = gFieldMapData->count30;
    OccsAlloc(n);
    D_00239558 = PTR(gFieldMapData->ofs34);
    OccsLoad(D_00239558, n);

    n = gFieldMapData->count20;
    EvtAreaAlloc(n);
    D_0023955C = PTR(gFieldMapData->ofs24);
    EvtAreaLoad(D_0023955C, n);

    n = gFieldMapData->count60;
    D_00239570 = PTR(gFieldMapData->ofs64);
    MapWallBuildChains(D_00239570, PTR(gFieldMapData->ofs5C), n);
    n = gFieldMapData->count68;
    D_00239574 = PTR(gFieldMapData->ofs6C);
    MapWallBuildCylinders(D_00239574, n);

    if (gFieldMapData->messages != 0) {
        MsgSetMapData(PTR(gFieldMapData->messages));
    } else {
        MsgSetMapData(NULL);
    }
    if (gFieldMapData->ofsA4 != 0) {
        CamScrSetTable(PTR(gFieldMapData->ofsA4));
    } else {
        CamScrSetTable(NULL);
    }
    if (gFieldMapData->ofsBC != 0) {
        D_0023A39C = gFieldMapData->countB8;
        D_0023A394 = PTR(gFieldMapData->ofsBC);
    } else {
        D_0023A39C = 0;
        D_0023A394 = NULL;
    }
    if (gFieldMapData->ofsAC != 0) {
        gShopData = PTR(gFieldMapData->ofsAC);
    } else {
        gShopData = NULL;
    }
    if (gFieldMapData->ofs9C != 0) {
        FldTreasurePlace(PTR(gFieldMapData->ofs9C), gFieldMapData->count98);
    }
    if (gFieldMapData->count50 != 0 && gFieldMapVersion >= 0x38F) {
        FldSndEmitterLoad(PTR(gFieldMapData->ofs54), gFieldMapData->count50);
    }
    n = gFieldMapData->countE0;
    ParticleEmitterAlloc(n);
    if (n != 0 && gFieldMapVersion >= 0x38F) {
        func_00203AD8(PTR(gFieldMapData->ofsE4), n);
    }
    n = gFieldMapData->countD8;
    ParticleAlloc(n);
    if (n != 0 && gFieldMapVersion >= 0x38F) {
        func_00203E88(PTR(gFieldMapData->ofsDC), n);
    }
    if (gFieldMapData->ofsC4 != 0) {
        D_00239528 = *(s16 *) ((u8 *) PTR(gFieldMapData->ofsC4) + 2);
    }
    if (gFieldMapData->flagC8 != 0) {
        D_00239584 = PTR(gFieldMapData->ofsCC);
    } else {
        D_00239584 = NULL;
    }
    if (gFieldMapData->ofsC4 != 0) {
        {
            s16 *p = PTR(gFieldMapData->ofsC4);
            s16 kind = *p;

            D_00239578 = p;
            FieldCamSetZoomMode(kind);
        }
        FldCamConfigLoad(D_00239578);
    }
    fldPathCount = gFieldMapData->unk80;
    fldPathTable = PTR(gFieldMapData->ofs84);
    fldPathNodeData = PTR(gFieldMapData->ofs8C);
    D_00239544 = PTR(gFieldMapData->ofs94);
}
