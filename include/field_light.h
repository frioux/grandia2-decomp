/* The lights of a field map, as the accessors and the object controls show them. */
#ifndef FIELD_LIGHT_H
#define FIELD_LIGHT_H

#include "common.h"
#include "field_model.h"

/* one light of the map; the first three are the ambient light, the sun and the extra colour */
typedef struct FieldLight {
    s16 number;
    s8 kind;
    u8 flags; /* FIELD_LIGHT_* */
    f32 pos[3];
    f32 direction[3];
    f32 range[2]; /* near, far */
    f32 ambient;
    f32 color[3];
    f32 spotAngle[2];
    f32 intensity[2]; /* diffuse, specular */
    void *target;     /* what it moves with: a ChrModel, or a part's matrix with FIELD_LIGHT_PART */
} FieldLight; /* size 0x48 */

#define FIELD_LIGHT_ON   1
#define FIELD_LIGHT_PART 2

/* the changes to the map's lights */
extern FieldLight *FldPointLightGet(s32 index);
extern FieldLight *FldPointLightFindById(s32 number);
extern FieldLight *FldPointLightAdd(s16 number);
extern void FldPointLightAttachPart(FieldLight *light, ChrModel *model, s32 part);

#endif
