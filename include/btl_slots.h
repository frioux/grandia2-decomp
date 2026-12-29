#ifndef BTL_SLOTS_H
#define BTL_SLOTS_H

/* What the battle modules call: the battle's own table (ExportTableInit, at
 * 0x108050) and the main executable's tables at 0x100000. NameSlot holds the
 * address of Name; tools/slots.py puts these names into the files. */


extern unsigned char njAddVectorSlot[];
#define njAddVector (*(s32 (**)(s32, s32))njAddVectorSlot)
extern unsigned char njCalcPointSlot[];
#define njCalcPoint (*(s32 (**)(s32, s32, s32))njCalcPointSlot)
extern unsigned char njCalcVectorSlot[];
#define njCalcVector (*(s32 (**)(s32, s32, s32))njCalcVectorSlot)
extern unsigned char njCnkEasyDrawMotionSlot[];
#define njCnkEasyDrawMotion (*(s32 (**)(s32, s32, f32))njCnkEasyDrawMotionSlot)
extern unsigned char njCnkEasyDrawObjectSlot[];
#define njCnkEasyDrawObject (*(s32 (**)(s32))njCnkEasyDrawObjectSlot)
extern unsigned char njCnkEasyMultiDrawMotionSlot[];
#define njCnkEasyMultiDrawMotion (*(s32 (**)(s32, s32, f32))njCnkEasyMultiDrawMotionSlot)
extern unsigned char njCnkEasyMultiDrawObjectSlot[];
#define njCnkEasyMultiDrawObject (*(s32 (**)(s32))njCnkEasyMultiDrawObjectSlot)
extern unsigned char njCnkSetEasyLightSlot[];
#define njCnkSetEasyLight (*(s32 (**)(f32, f32, f32))njCnkSetEasyLightSlot)
extern unsigned char njCnkSetEasyLightColorSlot[];
#define njCnkSetEasyLightColor (*(s32 (**)(f32, f32, f32))njCnkSetEasyLightColorSlot)
extern unsigned char njCnkSetEasyLightIntensitySlot[];
#define njCnkSetEasyLightIntensity (*(s32 (**)(f32, f32))njCnkSetEasyLightIntensitySlot)
extern unsigned char njCnkSetEasyMultiAmbientSlot[];
#define njCnkSetEasyMultiAmbient (*(s32 (**)(f32, f32, f32))njCnkSetEasyMultiAmbientSlot)
extern unsigned char njCnkSetEasyMultiLightSlot[];
#define njCnkSetEasyMultiLight (*(s32 (**)(s32))njCnkSetEasyMultiLightSlot)
extern unsigned char njCnkSetEasyMultiLightColorSlot[];
#define njCnkSetEasyMultiLightColor (*(s32 (**)(s32, f32, f32, f32))njCnkSetEasyMultiLightColorSlot)
extern unsigned char njCnkSetEasyMultiLightMatricesSlot[];
#define njCnkSetEasyMultiLightMatrices (*(s32 (**)(void))njCnkSetEasyMultiLightMatricesSlot)
extern unsigned char njCnkSetEasyMultiLightPointSlot[];
#define njCnkSetEasyMultiLightPoint (*(s32 (**)(s32, f32, f32, f32))njCnkSetEasyMultiLightPointSlot)
extern unsigned char njCnkSetEasyMultiLightRangeSlot[];
#define njCnkSetEasyMultiLightRange (*(s32 (**)(s32, f32, f32))njCnkSetEasyMultiLightRangeSlot)
extern unsigned char njCnkSetEasyMultiLightSwitchSlot[];
#define njCnkSetEasyMultiLightSwitch (*(s32 (**)(s32, s32))njCnkSetEasyMultiLightSwitchSlot)
extern unsigned char njCnkSetEasyMultiLightVectorSlot[];
#define njCnkSetEasyMultiLightVector (*(s32 (**)(f32, f32, f32))njCnkSetEasyMultiLightVectorSlot)
extern unsigned char func_002578D0Slot[];
#define func_002578D0 (*(s32 (**)(s32, f32, f32, f32))func_002578D0Slot)
extern unsigned char njCnkSetSimpleMultiAmbientSlot[];
#define njCnkSetSimpleMultiAmbient (*(s32 (**)(f32, f32, f32))njCnkSetSimpleMultiAmbientSlot)
extern unsigned char njCnkSetSimpleMultiLightSlot[];
#define njCnkSetSimpleMultiLight (*(s32 (**)(s32))njCnkSetSimpleMultiLightSlot)
extern unsigned char njCnkSetSimpleMultiLightColorSlot[];
#define njCnkSetSimpleMultiLightColor (*(s32 (**)(s32, f32, f32, f32))njCnkSetSimpleMultiLightColorSlot)
extern unsigned char njCnkSetSimpleMultiLightMatricesSlot[];
#define njCnkSetSimpleMultiLightMatrices (*(s32 (**)(void))njCnkSetSimpleMultiLightMatricesSlot)
extern unsigned char njCnkSetSimpleMultiLightSwitchSlot[];
#define njCnkSetSimpleMultiLightSwitch (*(s32 (**)(s32, s32))njCnkSetSimpleMultiLightSwitchSlot)
extern unsigned char func_00257B88Slot[];
#define func_00257B88 (*(s32 (**)(s32, f32, f32, f32))func_00257B88Slot)
extern unsigned char njCnkSimpleMultiDrawObjectSlot[];
#define njCnkSimpleMultiDrawObject (*(s32 (**)(s32))njCnkSimpleMultiDrawObjectSlot)
extern unsigned char njColorBlendingModeSlot[];
#define njColorBlendingMode (*(s32 (**)(s32, s32))njColorBlendingModeSlot)
extern unsigned char njControl3DSlot[];
#define njControl3D (*(s32 (**)(s32))njControl3DSlot)
extern unsigned char njCosSlot[];
#define njCos (*(f32 (**)(s32))njCosSlot)
extern unsigned char njDistanceP2LSlot[];
#define njDistanceP2L (*(f32 (**)(s32, s32, s32))njDistanceP2LSlot)
extern unsigned char njDistanceP2PSlot[];
#define njDistanceP2P (*(f32 (**)(s32, s32))njDistanceP2PSlot)
extern unsigned char njDrawPolygon3DExEndSlot[];
#define njDrawPolygon3DExEnd (*(s32 (**)(void))njDrawPolygon3DExEndSlot)
extern unsigned char njDrawPolygon3DExSetDataSlot[];
#define njDrawPolygon3DExSetData (*(s32 (**)(s32, s32))njDrawPolygon3DExSetDataSlot)
extern unsigned char njDrawPolygon3DExStartSlot[];
#define njDrawPolygon3DExStart (*(s32 (**)(s32))njDrawPolygon3DExStartSlot)
extern unsigned char njDrawSprite3DSlot[];
#define njDrawSprite3D (*(s32 (**)(s32, s32, s32))njDrawSprite3DSlot)
extern unsigned char njDrawTextureSlot[];
#define njDrawTexture (*(s32 (**)(s32, s32, s32, s32))njDrawTextureSlot)
extern unsigned char njDrawTexture3DSlot[];
#define njDrawTexture3D (*(s32 (**)(s32, s32, s32))njDrawTexture3DSlot)
extern unsigned char njDrawTexture3DExEndSlot[];
#define njDrawTexture3DExEnd (*(s32 (**)(void))njDrawTexture3DExEndSlot)
extern unsigned char njDrawTexture3DExSetDataSlot[];
#define njDrawTexture3DExSetData (*(s32 (**)(s32, s32))njDrawTexture3DExSetDataSlot)
extern unsigned char njDrawTexture3DExStartSlot[];
#define njDrawTexture3DExStart (*(s32 (**)(s32))njDrawTexture3DExStartSlot)
extern unsigned char njDrawTexture3DHSlot[];
#define njDrawTexture3DH (*(s32 (**)(s32, s32, s32))njDrawTexture3DHSlot)
extern unsigned char njDrawTexture3DHExEndSlot[];
#define njDrawTexture3DHExEnd (*(s32 (**)(void))njDrawTexture3DHExEndSlot)
extern unsigned char njDrawTexture3DHExSetDataSlot[];
#define njDrawTexture3DHExSetData (*(s32 (**)(s32, s32))njDrawTexture3DHExSetDataSlot)
extern unsigned char njDrawTexture3DHExStartSlot[];
#define njDrawTexture3DHExStart (*(s32 (**)(s32))njDrawTexture3DHExStartSlot)
extern unsigned char njDrawTriangle3DSlot[];
#define njDrawTriangle3D (*(s32 (**)(s32, s32, u32))njDrawTriangle3DSlot)
extern unsigned char njFogDisableSlot[];
#define njFogDisable (*(s32 (**)(void))njFogDisableSlot)
extern unsigned char njFogEnableSlot[];
#define njFogEnable (*(s32 (**)(void))njFogEnableSlot)
extern unsigned char njGetMatrixSlot[];
#define njGetMatrix (*(s32 (**)(s32))njGetMatrixSlot)
extern unsigned char njGetTextureNumSlot[];
#define njGetTextureNum (*(s32 (**)(void))njGetTextureNumSlot)
extern unsigned char njInnerProductSlot[];
#define njInnerProduct (*(f32 (**)(s32, s32))njInnerProductSlot)
extern unsigned char njLoadTextureSlot[];
#define njLoadTexture (*(s32 (**)(s32))njLoadTextureSlot)
extern unsigned char njMemCopy32Slot[];
#define njMemCopy32 (*(s32 (**)(s32, s32, s32))njMemCopy32Slot)
extern unsigned char njMemCopy4Slot[];
#define njMemCopy4 (*(s32 (**)(s32, s32, s32))njMemCopy4Slot)
extern unsigned char njPopMatrixExSlot[];
#define njPopMatrixEx (*(s32 (**)(void))njPopMatrixExSlot)
extern unsigned char njProjectScreenSlot[];
#define njProjectScreen (*(s32 (**)(s32, s32, s32))njProjectScreenSlot)
extern unsigned char njPushMatrixExSlot[];
#define njPushMatrixEx (*(s32 (**)(void))njPushMatrixExSlot)
extern unsigned char njQuadTextureEndSlot[];
#define njQuadTextureEnd (*(s32 (**)(void))njQuadTextureEndSlot)
extern unsigned char njQuadTextureStartSlot[];
#define njQuadTextureStart (*(s32 (**)(s32))njQuadTextureStartSlot)
extern unsigned char njReleaseTextureSlot[];
#define njReleaseTexture (*(s32 (**)(s32))njReleaseTextureSlot)
extern unsigned char njReLoadTextureNumSlot[];
#define njReLoadTextureNum (*(s32 (**)(s32, s32, s32, s32))njReLoadTextureNumSlot)
extern unsigned char njRotateSlot[];
#define njRotate (*(s32 (**)(s32, s32, s32))njRotateSlot)
extern unsigned char njRotateXSlot[];
#define njRotateX (*(s32 (**)(s32, s32))njRotateXSlot)
extern unsigned char njRotateXYZSlot[];
#define njRotateXYZ (*(s32 (**)(s32, s32, s32, s32))njRotateXYZSlot)
extern unsigned char njRotateYSlot[];
#define njRotateY (*(s32 (**)(s32, s32))njRotateYSlot)
extern unsigned char njRotateZSlot[];
#define njRotateZ (*(s32 (**)(s32, s32))njRotateZSlot)
extern unsigned char njScaleSlot[];
#define njScale (*(s32 (**)(s32, f32, f32, f32))njScaleSlot)
extern unsigned char njScalorSlot[];
#define njScalor (*(f32 (**)(s32))njScalorSlot)
extern unsigned char njSetCnkBlendModeSlot[];
#define njSetCnkBlendMode (*(s32 (**)(s32))njSetCnkBlendModeSlot)
extern unsigned char njSetConstantAttrSlot[];
#define njSetConstantAttr (*(s32 (**)(u32, s32))njSetConstantAttrSlot)
extern unsigned char njSetConstantMaterialSlot[];
#define njSetConstantMaterial (*(s32 (**)(s32))njSetConstantMaterialSlot)
extern unsigned char njSetMatrixSlot[];
#define njSetMatrix (*(s32 (**)(s32, s32))njSetMatrixSlot)
extern unsigned char njSetQuadTextureSlot[];
#define njSetQuadTexture (*(s32 (**)(s32, s32))njSetQuadTextureSlot)
extern unsigned char njSetTextureSlot[];
#define njSetTexture (*(s32 (**)(s32))njSetTextureSlot)
extern unsigned char njSetTextureInfoSlot[];
#define njSetTextureInfo (*(s32 (**)(s32, s32, s32, s32, s32))njSetTextureInfoSlot)
extern unsigned char njSetTextureNameSlot[];
#define njSetTextureName (*(s32 (**)(s32, s32, s32, s32))njSetTextureNameSlot)
extern unsigned char njSetTextureNumSlot[];
#define njSetTextureNum (*(s32 (**)(s32))njSetTextureNumSlot)
extern unsigned char njSinSlot[];
#define njSin (*(f32 (**)(s32))njSinSlot)
extern unsigned char njSqrtSlot[];
#define njSqrt (*(f32 (**)(f32))njSqrtSlot)
extern unsigned char njTranslateSlot[];
#define njTranslate (*(s32 (**)(s32, f32, f32, f32))njTranslateSlot)
extern unsigned char njUnitMatrixSlot[];
#define njUnitMatrix (*(s32 (**)(s32))njUnitMatrixSlot)
extern unsigned char njUnitVectorSlot[];
#define njUnitVector (*(s32 (**)(s32))njUnitVectorSlot)
extern unsigned char movSetSizeCallbackSlot[];
#define movSetSizeCallback (*(s32 (**)(s32, s32, s32))movSetSizeCallbackSlot)
extern unsigned char func_00256A78Slot[];
#define func_00256A78 (*(s32 (**)(s32, s32, s32))func_00256A78Slot)
extern unsigned char movSetBrightnessSlot[];
#define movSetBrightness (*(s32 (**)(s32, s32))movSetBrightnessSlot)
extern unsigned char movSetDarknessSlot[];
#define movSetDarkness (*(s32 (**)(s32, s32))movSetDarknessSlot)
extern unsigned char movSetBlendModeSlot[];
#define movSetBlendMode (*(s32 (**)(s32, s32))movSetBlendModeSlot)
extern unsigned char movSetPositionSlot[];
#define movSetPosition (*(s32 (**)(s32, f32, f32))movSetPositionSlot)
extern unsigned char movSetSizeSlot[];
#define movSetSize (*(s32 (**)(s32, f32, f32))movSetSizeSlot)
extern unsigned char movSetDepthSlot[];
#define movSetDepth (*(s32 (**)(s32, f32))movSetDepthSlot)
extern unsigned char movSetVertexColorSlot[];
#define movSetVertexColor (*(s32 (**)(s32, s32, f32, f32, f32, f32))movSetVertexColorSlot)
extern unsigned char func_00256BB0Slot[];
#define func_00256BB0 (*(s32 (**)(s32, s32))func_00256BB0Slot)
extern unsigned char memFreeSlot[];
#define memFree (*(s32 (**)(s32))memFreeSlot)
extern unsigned char memAllocSlot[];
#define memAlloc (*(s32 (**)(s32))memAllocSlot)
extern unsigned char acosfSlot[];
#define acosf (*(f32 (**)(f32))acosfSlot)
extern unsigned char asinfSlot[];
#define asinf (*(f32 (**)(f32))asinfSlot)
extern unsigned char atan2fSlot[];
#define atan2f (*(f32 (**)(f32, f32))atan2fSlot)
extern unsigned char atanfSlot[];
#define atanf (*(f32 (**)(f32))atanfSlot)
extern unsigned char floorfSlot[];
#define floorf (*(f32 (**)(f32))floorfSlot)
extern unsigned char logfSlot[];
#define logf (*(f32 (**)(f32))logfSlot)
extern unsigned char powfSlot[];
#define powf (*(f32 (**)(f32, f32))powfSlot)
extern unsigned char syRandSlot[];
#define syRand (*(s32 (**)(void))syRandSlot)
extern unsigned char sdGetStatusSlot[];
#define sdGetStatus (*(s32 (**)(s32, s32))sdGetStatusSlot)
extern unsigned char sdStopSlot[];
#define sdStop (*(s32 (**)(s32))sdStopSlot)
extern unsigned char njCnkGaMultiDrawObjectSlot[];
#define njCnkGaMultiDrawObject (*(s32 (**)(s32))njCnkGaMultiDrawObjectSlot)
extern unsigned char njCnkSetGaMultiAmbientSlot[];
#define njCnkSetGaMultiAmbient (*(s32 (**)(f32, f32, f32))njCnkSetGaMultiAmbientSlot)
extern unsigned char njCnkSetGaMultiExtraColorSwitchSlot[];
#define njCnkSetGaMultiExtraColorSwitch (*(s32 (**)(s32))njCnkSetGaMultiExtraColorSwitchSlot)
extern unsigned char njCnkSetGaMultiLightNumSlot[];
#define njCnkSetGaMultiLightNum (*(s32 (**)(s32))njCnkSetGaMultiLightNumSlot)
extern unsigned char njCnkSetGaMultiLightAlphaSlot[];
#define njCnkSetGaMultiLightAlpha (*(s32 (**)(s32, f32))njCnkSetGaMultiLightAlphaSlot)
extern unsigned char njCnkSetGaMultiLightColorSlot[];
#define njCnkSetGaMultiLightColor (*(s32 (**)(s32, f32, f32, f32))njCnkSetGaMultiLightColorSlot)
extern unsigned char njCnkSetGaMultiLightMatricesSlot[];
#define njCnkSetGaMultiLightMatrices (*(s32 (**)(void))njCnkSetGaMultiLightMatricesSlot)
extern unsigned char njCnkSetGaMultiLightSpecularSlot[];
#define njCnkSetGaMultiLightSpecular (*(s32 (**)(s32, s32))njCnkSetGaMultiLightSpecularSlot)
extern unsigned char njCnkSetGaMultiLightSpecularIntensitySlot[];
#define njCnkSetGaMultiLightSpecularIntensity (*(s32 (**)(s32, f32))njCnkSetGaMultiLightSpecularIntensitySlot)
extern unsigned char njCnkSetGaMultiLightVectorSlot[];
#define njCnkSetGaMultiLightVector (*(s32 (**)(f32, f32, f32))njCnkSetGaMultiLightVectorSlot)
extern unsigned char func_0025E0B8Slot[];
#define func_0025E0B8 (*(s32 (**)(s32))func_0025E0B8Slot)
extern unsigned char func_0011A2C8Slot[];
#define func_0011A2C8 (*(s32 (**)(s32, s32))func_0011A2C8Slot)
extern unsigned char func_0011A370Slot[];
#define func_0011A370 (*(s32 (**)(s32))func_0011A370Slot)
extern unsigned char func_0011A400Slot[];
#define func_0011A400 (*(s32 (**)(s32))func_0011A400Slot)
extern unsigned char CameraStartSlot[];
#define CameraStart (*(s32 (**)(s32, s32, s32, s32))CameraStartSlot)
extern unsigned char func_00125CE0Slot[];
#define func_00125CE0 (*(s32 (**)(s32, s32, s32))func_00125CE0Slot)
extern unsigned char func_0011CE28Slot[];
#define func_0011CE28 (*(s32 (**)(s32, s32, s32))func_0011CE28Slot)
extern unsigned char func_0011E418Slot[];
#define func_0011E418 (*(s32 (**)(s32))func_0011E418Slot)
extern unsigned char func_0011DEB0Slot[];
#define func_0011DEB0 (*(s32 (**)(s32, s32))func_0011DEB0Slot)
extern unsigned char UnitHitReactionSlot[];
#define UnitHitReaction (*(s32 (**)(s32, s32, f32, s32))UnitHitReactionSlot)
extern unsigned char func_0011E278Slot[];
#define func_0011E278 (*(s32 (**)(s32, s32, s32))func_0011E278Slot)
extern unsigned char func_0011E0F0Slot[];
#define func_0011E0F0 (*(s32 (**)(s32, s32))func_0011E0F0Slot)
extern unsigned char func_001206A8Slot[];
#define func_001206A8 (*(s32 (**)(s32, s32, f32, f32, f32))func_001206A8Slot)
extern unsigned char PtclBtlDustSpawnSlot[];
#define PtclBtlDustSpawn (*(s32 (**)(s32, f32, f32, s32))PtclBtlDustSpawnSlot)
extern unsigned char func_0011BA80Slot[];
#define func_0011BA80 (*(s32 (**)(s32, s32, s32))func_0011BA80Slot)
extern unsigned char func_0012BD10Slot[];
#define func_0012BD10 (*(s32 (**)(f32, f32, f32))func_0012BD10Slot)
extern unsigned char func_0012BD38Slot[];
#define func_0012BD38 (*(s32 (**)(s32, s32))func_0012BD38Slot)
extern unsigned char func_00117848Slot[];
#define func_00117848 (*(s32 (**)(s32, u32, s32, s32))func_00117848Slot)
extern unsigned char func_0012B4D0Slot[];
#define func_0012B4D0 (*(s32 (**)(s32))func_0012B4D0Slot)
extern unsigned char func_00131F40Slot[];
#define func_00131F40 (*(s32 (**)(s32, s32))func_00131F40Slot)
extern unsigned char func_0012ECA0Slot[];
#define func_0012ECA0 (*(s32 (**)(s32, s32, s32))func_0012ECA0Slot)
extern unsigned char func_0012ED98Slot[];
#define func_0012ED98 (*(s32 (**)(s32))func_0012ED98Slot)
extern unsigned char BtlUnitMoveTowardSlot[];
#define BtlUnitMoveToward (*(s32 (**)(s32, s32, f32, f32, s32))BtlUnitMoveTowardSlot)
extern unsigned char func_0012A5B0Slot[];
#define func_0012A5B0 (*(s32 (**)(s32, s32, f32, s32))func_0012A5B0Slot)
extern unsigned char func_0012A490Slot[];
#define func_0012A490 (*(s32 (**)(s32))func_0012A490Slot)
extern unsigned char BtlUnitMoveClampedSlot[];
#define BtlUnitMoveClamped (*(s32 (**)(s32, f32, f32))BtlUnitMoveClampedSlot)
extern unsigned char func_0011F6F0Slot[];
#define func_0011F6F0 (*(s32 (**)(s32, s32, s32, s32))func_0011F6F0Slot)
extern unsigned char PanelSetValueSlot[];
#define PanelSetValue (*(s32 (**)(s32, s32, s32))PanelSetValueSlot)
extern unsigned char func_001332E0Slot[];
#define func_001332E0 (*(s32 (**)(s32))func_001332E0Slot)
extern unsigned char func_001217A0Slot[];
#define func_001217A0 (*(s32 (**)(s32))func_001217A0Slot)
extern unsigned char func_00121848Slot[];
#define func_00121848 (*(s32 (**)(s32))func_00121848Slot)
extern unsigned char func_001218A8Slot[];
#define func_001218A8 (*(s32 (**)(f32, f32, f32, f32, f32))func_001218A8Slot)
extern unsigned char func_00121920Slot[];
#define func_00121920 (*(s32 (**)(f32, f32, f32, f32))func_00121920Slot)
extern unsigned char func_00121A38Slot[];
#define func_00121A38 (*(s32 (**)(f32, f32))func_00121A38Slot)
extern unsigned char func_00121A68Slot[];
#define func_00121A68 (*(s32 (**)(s32, f32, f32, f32))func_00121A68Slot)
extern unsigned char func_00121AB0Slot[];
#define func_00121AB0 (*(s32 (**)(s32, f32))func_00121AB0Slot)
extern unsigned char func_00121B18Slot[];
#define func_00121B18 (*(s32 (**)(s32, f32, f32, f32, f32))func_00121B18Slot)
extern unsigned char func_00121B68Slot[];
#define func_00121B68 (*(s32 (**)(s32, f32, f32))func_00121B68Slot)
extern unsigned char func_00122150Slot[];
#define func_00122150 (*(s32 (**)(s32, s32))func_00122150Slot)
extern unsigned char DrawViewSetSlot[];
#define DrawViewSet (*(s32 (**)(s32))DrawViewSetSlot)
extern unsigned char func_00123488Slot[];
#define func_00123488 (*(s32 (**)(s32, s32, s32, f32))func_00123488Slot)
extern unsigned char EffectLoadSlot[];
#define EffectLoad (*(s32 (**)(s32, s32, f32))EffectLoadSlot)
extern unsigned char func_0015E058Slot[];
#define func_0015E058 (*(s32 (**)(void))func_0015E058Slot)
extern unsigned char func_0015E388Slot[];
#define func_0015E388 (*(s32 (**)(s32, s32))func_0015E388Slot)
extern unsigned char func_0010F410Slot[];
#define func_0010F410 (*(s32 (**)(s32))func_0010F410Slot)
extern unsigned char BattleFreeSlot[];
#define BattleFree (*(s32 (**)(s32))BattleFreeSlot)
extern unsigned char func_0010F748Slot[];
#define func_0010F748 (*(s32 (**)(s32))func_0010F748Slot)
extern unsigned char func_0010F878Slot[];
#define func_0010F878 (*(s32 (**)(s32, s32))func_0010F878Slot)
extern unsigned char PackEntrySlot[];
#define PackEntry (*(s32 (**)(s32, s32))PackEntrySlot)
extern unsigned char PackEntryCopySlot[];
#define PackEntryCopy (*(s32 (**)(s32, s32))PackEntryCopySlot)
extern unsigned char UnitPartPositionSlot[];
#define UnitPartPosition (*(s32 (**)(s32, s32))UnitPartPositionSlot)
extern unsigned char func_00118688Slot[];
#define func_00118688 (*(f32 (**)(s32))func_00118688Slot)
extern unsigned char func_00118738Slot[];
#define func_00118738 (*(f32 (**)(s32))func_00118738Slot)
extern unsigned char func_00114D80Slot[];
#define func_00114D80 (*(s32 (**)(void))func_00114D80Slot)
extern unsigned char func_00114E50Slot[];
#define func_00114E50 (*(s32 (**)(void))func_00114E50Slot)
extern unsigned char func_00114FF0Slot[];
#define func_00114FF0 (*(s32 (**)(s32, s32))func_00114FF0Slot)
extern unsigned char func_0012D148Slot[];
#define func_0012D148 (*(s32 (**)(s32))func_0012D148Slot)
extern unsigned char func_00125098Slot[];
#define func_00125098 (*(s32 (**)(s32))func_00125098Slot)
extern unsigned char EnvShadowSetLightBlendSlot[];
#define EnvShadowSetLightBlend (*(s32 (**)(f32))EnvShadowSetLightBlendSlot)
extern unsigned char SePlayHeldSlot[];
#define SePlayHeld (*(s32 (**)(s32, s32))SePlayHeldSlot)
extern unsigned char func_001191E8Slot[];
#define func_001191E8 (*(s32 (**)(s32, s32, f32, f32, f32, f32))func_001191E8Slot)
extern unsigned char ActionSetHandlerSlot[];
#define ActionSetHandler (*(s32 (**)(s32, s32))ActionSetHandlerSlot)
extern unsigned char func_00156CA8Slot[];
#define func_00156CA8 (*(s32 (**)(s32, s32))func_00156CA8Slot)
extern unsigned char func_00158A78Slot[];
#define func_00158A78 (*(s32 (**)(s32))func_00158A78Slot)
extern unsigned char func_0014E698Slot[];
#define func_0014E698 (*(s32 (**)(s32, s32))func_0014E698Slot)
extern unsigned char ActionPartyMoveBeginSlot[];
#define ActionPartyMoveBegin (*(s32 (**)(s32))ActionPartyMoveBeginSlot)
extern unsigned char func_0010AFD0Slot[];
#define func_0010AFD0 (*(s32 (**)(s32, s32))func_0010AFD0Slot)
extern unsigned char func_0010B058Slot[];
#define func_0010B058 (*(s32 (**)(s32))func_0010B058Slot)
extern unsigned char BtlCircleSegIntersectSlot[];
#define BtlCircleSegIntersect (*(s32 (**)(s32, s32, s32))BtlCircleSegIntersectSlot)
extern unsigned char func_0010C048Slot[];
#define func_0010C048 (*(s32 (**)(s32, s32, s32))func_0010C048Slot)
extern unsigned char KeyListFindSlot[];
#define KeyListFind (*(s32 (**)(s32, s32, s32))KeyListFindSlot)
extern unsigned char func_0010C1B0Slot[];
#define func_0010C1B0 (*(s32 (**)(s32))func_0010C1B0Slot)
extern unsigned char func_0010C748Slot[];
#define func_0010C748 (*(s32 (**)(s32))func_0010C748Slot)
extern unsigned char func_0010C130Slot[];
#define func_0010C130 (*(f32 (**)(s32, s32, s32))func_0010C130Slot)
extern unsigned char func_0010C908Slot[];
#define func_0010C908 (*(s32 (**)(s32, f32))func_0010C908Slot)
extern unsigned char func_0010C988Slot[];
#define func_0010C988 (*(s32 (**)(s32, s32))func_0010C988Slot)
extern unsigned char func_00159610Slot[];
#define func_00159610 (*(s32 (**)(s32, s32, s32))func_00159610Slot)
extern unsigned char func_0010C460Slot[];
#define func_0010C460 (*(s32 (**)(s32, s32, s32))func_0010C460Slot)
extern unsigned char func_0010D370Slot[];
#define func_0010D370 (*(s32 (**)(s32, s32, f32))func_0010D370Slot)
extern unsigned char func_0010D8F0Slot[];
#define func_0010D8F0 (*(s32 (**)(s32, s32, s32))func_0010D8F0Slot)
extern unsigned char func_0010D5D8Slot[];
#define func_0010D5D8 (*(s32 (**)(s32, s32, s32))func_0010D5D8Slot)
extern unsigned char func_0010D790Slot[];
#define func_0010D790 (*(s32 (**)(s32, s32))func_0010D790Slot)
extern unsigned char ShakeOffsetSlot[];
#define ShakeOffset (*(s32 (**)(s32, f32, f32, f32))ShakeOffsetSlot)
extern unsigned char func_0012F400Slot[];
#define func_0012F400 (*(s32 (**)(s32, s32, s32, s32, s32))func_0012F400Slot)
extern unsigned char func_0012F5B8Slot[];
#define func_0012F5B8 (*(s32 (**)(s32))func_0012F5B8Slot)
extern unsigned char PointTrailCreateSlot[];
#define PointTrailCreate (*(s32 (**)(s32, s32, s32, s32, f32, f32))PointTrailCreateSlot)
extern unsigned char func_001304C8Slot[];
#define func_001304C8 (*(s32 (**)(s32))func_001304C8Slot)
extern unsigned char func_00130518Slot[];
#define func_00130518 (*(s32 (**)(s32, u32, s32))func_00130518Slot)
extern unsigned char func_00117BC8Slot[];
#define func_00117BC8 (*(s32 (**)(s32))func_00117BC8Slot)
extern unsigned char func_00117C88Slot[];
#define func_00117C88 (*(s32 (**)(s32, s32, s32))func_00117C88Slot)
extern unsigned char func_00117D18Slot[];
#define func_00117D18 (*(s32 (**)(s32, s32, s32))func_00117D18Slot)
extern unsigned char func_00117EE8Slot[];
#define func_00117EE8 (*(s32 (**)(s32, s32, f32, f32, f32))func_00117EE8Slot)
extern unsigned char MessageShowSlot[];
#define MessageShow (*(s32 (**)(s32, s32, s32))MessageShowSlot)
extern unsigned char func_0012E220Slot[];
#define func_0012E220 (*(s32 (**)(s32, f32))func_0012E220Slot)
extern unsigned char func_00138B18Slot[];
#define func_00138B18 (*(s32 (**)(s32))func_00138B18Slot)
extern unsigned char func_00126978Slot[];
#define func_00126978 (*(s32 (**)(s32, f32, f32, f32, f32, s32))func_00126978Slot)
extern unsigned char func_001269F8Slot[];
#define func_001269F8 (*(s32 (**)(f32, f32))func_001269F8Slot)
extern unsigned char func_00136A68Slot[];
#define func_00136A68 (*(s32 (**)(s32))func_00136A68Slot)
extern unsigned char func_00156718Slot[];
#define func_00156718 (*(s32 (**)(s32))func_00156718Slot)
extern unsigned char func_00158C98Slot[];
#define func_00158C98 (*(s32 (**)(s32))func_00158C98Slot)
extern unsigned char SoundSetVolumeSlot[];
#define SoundSetVolume (*(s32 (**)(s32, s32, s32))SoundSetVolumeSlot)
extern unsigned char SePlaySlot[];
#define SePlay (*(s32 (**)(s32, s32))SePlaySlot)
extern unsigned char BankLoadAsyncSlot[];
#define BankLoadAsync (*(s32 (**)(s32, s32))BankLoadAsyncSlot)
extern unsigned char func_0010DB10Slot[];
#define func_0010DB10 (*(s32 (**)(s32, s32))func_0010DB10Slot)
extern unsigned char func_0010DB98Slot[];
#define func_0010DB98 (*(s32 (**)(s32, s32))func_0010DB98Slot)
extern unsigned char SePlayExSlot[];
#define SePlayEx (*(s32 (**)(s32, s32, s32, s32))SePlayExSlot)
extern unsigned char VoicePlayStreamSlot[];
#define VoicePlayStream (*(s32 (**)(s32))VoicePlayStreamSlot)
extern unsigned char VoicePlayStoredSlot[];
#define VoicePlayStored (*(s32 (**)(void))VoicePlayStoredSlot)
extern unsigned char ArchiveReadAsyncSlot[];
#define ArchiveReadAsync (*(s32 (**)(s32, s32, s32))ArchiveReadAsyncSlot)
extern unsigned char ArchiveReadSlot[];
#define ArchiveRead (*(s32 (**)(s32, s32, s32))ArchiveReadSlot)

#endif
