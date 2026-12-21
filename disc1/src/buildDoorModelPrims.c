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

extern s32 *pDoor;
s32 buildModelGt3Primitives(u8 *arg0, s32 arg1, s32 arg2);

/**
 * Builds GT3 primitives for a door model: sets the packet color, computes
 * TMD-relative primitive pointers, builds the primitives via buildModelGt3Primitives,
 * and updates the door model's packet pointer.
 */
void buildDoorModelPrims(u8 *pWork, u32 primIndex) {
    s32 *pDoorModel;
    s32 *pTmd;

    pDoorModel = pDoor;
    pTmd = (s32 *)pDoorModel[1];
    *(s32 *)(pWork + 0x7C) = 0x808080;
    *(s32 *)(pWork + 0x14) = (s32)(pTmd + primIndex * 0xE);
    *(s32 *)(pWork + 0x1C) = (s32)(pTmd + primIndex * 0xE + 7);
    pTmd = (s32 *)buildModelGt3Primitives(pWork + 0x10, pDoorModel[0], 0);
    ((s32 *)pDoor)[0] = (s32)pTmd;
}
