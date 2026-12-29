#include "field_map.h"

/* a section of the header, `ofs` bytes from its start */
#define PTR(ofs) ((void *) ((u8 *) gFieldMapData + (ofs)))

extern MapHeader *gFieldMapData;
extern void *gMapModelRecords;
extern void *gMapEntranceRecords;
extern void *gOccRecords;
extern void *gOccsRecords;
extern void *gEvtAreaRecords;
extern void *gChrTenantAreaRecords;
extern void *gChrTenantTrackRecords;
extern void *gChrTenantRecords;
extern void *gMapWallChainRecords;
extern void *gMapWallCylinderRecords;
extern s16 *gFieldCamConfigData;
extern void *gFieldLightPresetData;
extern void *fldPathTable;
extern void *fldPathNodeData;
extern void *fldPathEventData;
extern s32 fldPathCount;
extern s32 D_00239528;
extern s32 gFieldMapVersion;
extern void *gShopData;
extern void *gFieldMapCompassPlaces;
extern s32 gFieldMapCompassPlaceCount;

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
extern void ParticleEmitterLoad(void *, s32);
extern void ParticleAlloc(s32);
extern void ParticleLoad(void *, s32);
extern void FieldCamSetZoomMode(s32);
extern void FldCamConfigLoad(void *);

void FieldMapSetup(void) {
    s32 n;

    n = gFieldMapData->count18;
    gMapModelRecords = PTR(gFieldMapData->ofs1C);
    MapModelPlace(gMapModelRecords, n);

    n = gFieldMapData->count08;
    MapEntranceSetCount(n);
    gMapEntranceRecords = PTR(gFieldMapData->ofs0C);
    MapEntranceLoad(gMapEntranceRecords, n);

    n = gFieldMapData->count38;
    ChrTenantAreaAlloc(n);
    gChrTenantAreaRecords = PTR(gFieldMapData->ofs3C);
    ChrTenantAreaLoad(gChrTenantAreaRecords, n);

    n = gFieldMapData->count40;
    ChrTenantTrackAlloc(n);
    gChrTenantTrackRecords = PTR(gFieldMapData->ofs44);
    ChrTenantTrackLoad(gChrTenantTrackRecords, n);

    n = gFieldMapData->count48;
    ChrTenantAlloc(n);
    if (n > 0) {
        gChrTenantRecords = PTR(gFieldMapData->ofs4C);
        ChrTenantSetupAll(gChrTenantRecords, n);
    }

    if (gFieldMapData->ofs74 != 0) {
        FldPointLightLoad(PTR(gFieldMapData->ofs74), gFieldMapData->count70);
    } else {
        FldPointLightLoad(NULL, 0);
    }

    n = gFieldMapData->count28;
    OccAlloc(n);
    gOccRecords = PTR(gFieldMapData->ofs2C);
    OccConvertRecords(gOccRecords, n);

    n = gFieldMapData->count30;
    OccsAlloc(n);
    gOccsRecords = PTR(gFieldMapData->ofs34);
    OccsLoad(gOccsRecords, n);

    n = gFieldMapData->count20;
    EvtAreaAlloc(n);
    gEvtAreaRecords = PTR(gFieldMapData->ofs24);
    EvtAreaLoad(gEvtAreaRecords, n);

    n = gFieldMapData->count60;
    gMapWallChainRecords = PTR(gFieldMapData->ofs64);
    MapWallBuildChains(gMapWallChainRecords, PTR(gFieldMapData->ofs5C), n);
    n = gFieldMapData->count68;
    gMapWallCylinderRecords = PTR(gFieldMapData->ofs6C);
    MapWallBuildCylinders(gMapWallCylinderRecords, n);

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
        gFieldMapCompassPlaceCount = gFieldMapData->countB8;
        gFieldMapCompassPlaces = PTR(gFieldMapData->ofsBC);
    } else {
        gFieldMapCompassPlaceCount = 0;
        gFieldMapCompassPlaces = NULL;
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
        ParticleEmitterLoad(PTR(gFieldMapData->ofsE4), n);
    }
    n = gFieldMapData->countD8;
    ParticleAlloc(n);
    if (n != 0 && gFieldMapVersion >= 0x38F) {
        ParticleLoad(PTR(gFieldMapData->ofsDC), n);
    }
    if (gFieldMapData->ofsC4 != 0) {
        D_00239528 = *(s16 *) ((u8 *) PTR(gFieldMapData->ofsC4) + 2);
    }
    if (gFieldMapData->flagC8 != 0) {
        gFieldLightPresetData = PTR(gFieldMapData->ofsCC);
    } else {
        gFieldLightPresetData = NULL;
    }
    if (gFieldMapData->ofsC4 != 0) {
        {
            s16 *p = PTR(gFieldMapData->ofsC4);
            s16 kind = *p;

            gFieldCamConfigData = p;
            FieldCamSetZoomMode(kind);
        }
        FldCamConfigLoad(gFieldCamConfigData);
    }
    fldPathCount = gFieldMapData->unk80;
    fldPathTable = PTR(gFieldMapData->ofs84);
    fldPathNodeData = PTR(gFieldMapData->ofs8C);
    fldPathEventData = PTR(gFieldMapData->ofs94);
}
