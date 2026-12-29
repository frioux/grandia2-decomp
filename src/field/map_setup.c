/* Setting up a loaded map. */
#include "field_map.h"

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
extern void ParticleWindAlloc(s32);
extern void ParticleWindLoad(void *, s32);
extern void FieldCamSetZoomMode(s32);
extern void FldCamConfigLoad(void *);

/* Hands each section of the loaded map's data to the subsystem it is for. */
void FieldMapSetup(void) {
    s32 n;

    n = gFieldMapData->modelCount;
    gMapModelRecords = PTR(gFieldMapData->models);
    MapModelPlace(gMapModelRecords, n);

    n = gFieldMapData->entranceCount;
    MapEntranceSetCount(n);
    gMapEntranceRecords = PTR(gFieldMapData->entrances);
    MapEntranceLoad(gMapEntranceRecords, n);

    n = gFieldMapData->tenantAreaCount;
    ChrTenantAreaAlloc(n);
    gChrTenantAreaRecords = PTR(gFieldMapData->tenantAreas);
    ChrTenantAreaLoad(gChrTenantAreaRecords, n);

    n = gFieldMapData->tenantTrackCount;
    ChrTenantTrackAlloc(n);
    gChrTenantTrackRecords = PTR(gFieldMapData->tenantTracks);
    ChrTenantTrackLoad(gChrTenantTrackRecords, n);

    n = gFieldMapData->tenantCount;
    ChrTenantAlloc(n);
    if (n > 0) {
        gChrTenantRecords = PTR(gFieldMapData->tenants);
        ChrTenantSetupAll(gChrTenantRecords, n);
    }

    if (gFieldMapData->lights != 0) {
        FldPointLightLoad(PTR(gFieldMapData->lights), gFieldMapData->lightCount);
    } else {
        FldPointLightLoad(NULL, 0);
    }

    n = gFieldMapData->occCount;
    OccAlloc(n);
    gOccRecords = PTR(gFieldMapData->occs);
    OccConvertRecords(gOccRecords, n);

    n = gFieldMapData->occsCount;
    OccsAlloc(n);
    gOccsRecords = PTR(gFieldMapData->occsRecords);
    OccsLoad(gOccsRecords, n);

    n = gFieldMapData->areaCount;
    EvtAreaAlloc(n);
    gEvtAreaRecords = PTR(gFieldMapData->areas);
    EvtAreaLoad(gEvtAreaRecords, n);

    n = gFieldMapData->wallChainCount;
    gMapWallChainRecords = PTR(gFieldMapData->wallChains);
    MapWallBuildChains(gMapWallChainRecords, PTR(gFieldMapData->wallPoints), n);
    n = gFieldMapData->wallCircleCount;
    gMapWallCylinderRecords = PTR(gFieldMapData->wallCircles);
    MapWallBuildCylinders(gMapWallCylinderRecords, n);

    if (gFieldMapData->messages != 0) {
        MsgSetMapData(PTR(gFieldMapData->messages));
    } else {
        MsgSetMapData(NULL);
    }
    if (gFieldMapData->camScripts != 0) {
        CamScrSetTable(PTR(gFieldMapData->camScripts));
    } else {
        CamScrSetTable(NULL);
    }
    if (gFieldMapData->compassPlaces != 0) {
        gFieldMapCompassPlaceCount = gFieldMapData->compassCount;
        gFieldMapCompassPlaces = PTR(gFieldMapData->compassPlaces);
    } else {
        gFieldMapCompassPlaceCount = 0;
        gFieldMapCompassPlaces = NULL;
    }
    if (gFieldMapData->shop != 0) {
        gShopData = PTR(gFieldMapData->shop);
    } else {
        gShopData = NULL;
    }
    if (gFieldMapData->treasures != 0) {
        FldTreasurePlace(PTR(gFieldMapData->treasures), gFieldMapData->treasureCount);
    }
    if (gFieldMapData->emitterCount != 0 && gFieldMapVersion >= 0x38F) {
        FldSndEmitterLoad(PTR(gFieldMapData->emitters), gFieldMapData->emitterCount);
    }
    n = gFieldMapData->particleCount;
    ParticleEmitterAlloc(n);
    if (n != 0 && gFieldMapVersion >= 0x38F) {
        ParticleEmitterLoad(PTR(gFieldMapData->particles), n);
    }
    n = gFieldMapData->windCount;
    ParticleWindAlloc(n);
    if (n != 0 && gFieldMapVersion >= 0x38F) {
        ParticleWindLoad(PTR(gFieldMapData->winds), n);
    }
    if (gFieldMapData->camConfig != 0) {
        D_00239528 = ((s16 *)PTR(gFieldMapData->camConfig))[1];
    }
    if (gFieldMapData->hasTimes != 0) {
        gFieldLightPresetData = PTR(gFieldMapData->times);
    } else {
        gFieldLightPresetData = NULL;
    }
    if (gFieldMapData->camConfig != 0) {
        {
            s16 *p = PTR(gFieldMapData->camConfig);
            s16 kind = *p;

            gFieldCamConfigData = p;
            FieldCamSetZoomMode(kind);
        }
        FldCamConfigLoad(gFieldCamConfigData);
    }
    fldPathCount = gFieldMapData->pathCount;
    fldPathTable = PTR(gFieldMapData->paths);
    fldPathNodeData = PTR(gFieldMapData->pathNodes);
    fldPathEventData = PTR(gFieldMapData->pathEvents);
}
