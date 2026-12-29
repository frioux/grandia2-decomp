#ifndef FIELD_MAP_H
#define FIELD_MAP_H

#include "common.h"

/* The map load: docs/map-loading.md. */

/* a file that may be compressed: the archives' entries often are */
#define PACKED_MAGIC 0x4332364C /* "L62C" */

typedef struct {
    u32 magic;
    u32 packedSize;
    u32 size;
    u8 data[1];
} PackedFile;

/* The first file of a map's archive: a header of counts and offsets from its
   start, one pair per subsystem. */
typedef struct {
    u8 pad00[4];
    s32 version;   /* 0x04 */
    s32 entranceCount;
    s32 entrances;
    u8 pad10[8];
    s32 modelCount;
    s32 models;
    s32 areaCount;
    s32 areas;
    s32 occCount;
    s32 occs;
    s32 occsCount;
    s32 occsRecords;
    s32 tenantAreaCount;
    s32 tenantAreas;
    s32 tenantTrackCount;
    s32 tenantTracks;
    s32 tenantCount;
    s32 tenants;
    s32 emitterCount;
    s32 emitters;
    u8 pad58[4];
    s32 wallPoints;
    s32 wallChainCount;
    s32 wallChains;
    s32 wallCircleCount;
    s32 wallCircles;
    s32 lightCount;
    s32 lights;
    u8 pad78[4];
    s32 messages;  /* 0x7C: MsgSetMapData's block */
    s32 pathCount;
    s32 paths;
    u8 pad88[4];
    s32 pathNodes;
    u8 pad90[4];
    s32 pathEvents;
    s32 treasureCount;
    s32 treasures;
    u8 padA0[4];
    s32 camScripts;
    u8 padA8[4];
    s32 shop;
    u8 padB0[8];
    s32 compassCount;
    s32 compassPlaces;
    u8 padC0[4];
    s32 camConfig;
    s32 hasTimes;
    s32 times;
    u8 padD0[8];
    s32 windCount;
    s32 winds;
    s32 particleCount;
    s32 particles;
    u8 padE8[8];
    s32 objArenaSize;       /* 0xF0: the sizes of the archive's other files */
    s32 objKeptSize;
    s32 tenantArenaSize;
    s32 tenantKeptSize;
    s32 texSize;            /* 0x100 */
    s32 unk104;
    s32 timeOfDaySize;
    s32 unk10C;
    s32 bgSize;             /* 0x110 */
} MapHeader;

/* what a map looks like at one time of the day */
typedef struct {
    u8 pad0[2];
    u16 flags;              /* MAP_TIME_* */
    f32 ambient;
    f32 ambientColor[3];
    f32 sunPitch;           /* degrees */
    f32 sunYaw;
    f32 sunDiffuse;
    f32 sunSpecular;
    f32 sunColor[3];
    f32 extra;
    f32 extraColor[3];
    f32 specThreshold[3];
    f32 specOffset[3];
    f32 fogColor[3];        /* 0 to 1 */
    f32 fogNear;            /* the fog is fogNearAmount here */
    f32 fogFar;             /* and fogFarAmount here */
    f32 fogNearAmount;
    f32 fogFarAmount;
} MapTimeSetting; /* size 0x74 */

#define MAP_TIME_AMBIENT 1 /* the ambient light is on */
#define MAP_TIME_SUN     2
#define MAP_TIME_EXTRA   4

/* a map's settings, taken from its file as it loads */
typedef struct {
    u8 pad0[4];
    s32 flags;              /* MAP_CAM_* */
    s16 quietStream;        /* 1: the music plays quieter */
    s16 soundControl;       /* what sdControl command 1 takes */
    f32 yaw;                /* the camera's, in degrees, on entering */
    f32 yawLimit[2];        /* least, most; the other way round when the range goes through 180 */
    f32 unk18[3];           /* from the map; never read */
    f32 camPitch;           /* with MAP_CAM_OWN, instead of the distance mode's */
    f32 camYaw;
    f32 camZoom;
    f32 camFov;
    s32 battle[3];          /* handed on to the battles */
    struct {
        u8 chr;
        u8 obj;
    } member[5];            /* who stands for each member on the party picking screen */
    MapTimeSetting *times;  /* one for each time of the day */
} MapConfig;

#define MAP_CAM_OWN       1    /* the map sets the camera's angle, zoom and fov */
#define MAP_CAM_TILT      8    /* and the player may tilt it all the same */
#define MAP_CAM_YAW_LIMIT 0x10

/* the settings of the map the party is on */
extern MapConfig *FldCamConfigGet(void);

#endif
