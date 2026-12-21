/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 buildModelGt3Primitives();
s32 PresetObjectGT4_neo();
s32 Mapping_tmd();
extern s32 gRodemBufPtr;
extern s32 gCurrentModelId;
extern char gRoomObjects[];

/**
 * Sets up the model of one room object: looks the object up in the room object table by index, remaps
 * its TMD when the model id changed, writes the model parameters and builds its GT3 primitives and GT4
 * packets into the RODEM buffer.
 */
void setupRoomObjectModel(s32 objIndex, s32 modelId) {
    s32 bufPtr;
    void *pModel;
    void *pObj;

    pObj = (objIndex * 0x1F8) + gRoomObjects;
    if (gCurrentModelId != modelId) {
        gCurrentModelId = modelId;
        Mapping_tmd(1, modelId, M2C_FIELD(pObj, u8 *, 0x104), M2C_FIELD(pObj, u8 *, 0x105));
    }
    pModel = pObj + 0x10;
    M2C_FIELD(pObj, s32 *, 0x14) = (s32) (modelId + 0xC);
    M2C_FIELD(pObj, s32 *, 4) = 0;
    M2C_FIELD(pObj, s32 *, 0x1C) = (s32) (modelId + 0x28);
    M2C_FIELD(pObj, s32 *, 0x7C) = 0x808080;
    bufPtr = buildModelGt3Primitives(pModel, gRodemBufPtr, 0);
    gRodemBufPtr = bufPtr;
    gRodemBufPtr = PresetObjectGT4_neo(pModel, bufPtr, 0);
}


