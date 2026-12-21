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

/**
 * Reads three s16 direction values from the scenario script stream and stores them into the target
 * entity's direction fields at 0x74/0x76/0x78, then advances the stream by 8 and returns 1. One of the
 * sce script-command handlers.
 */
s32 sceSetEmDir(void *pSce) {
    s32 dirX;
    s32 dirY;
    s32 dirZ;
    u8 *pData;
    void *pEm;

    pData = M2C_FIELD(pSce, u8 **, 0x1C);
    pEm = M2C_FIELD(pSce, void **, 0x154);
    dirY = M2C_FIELD(pData, s16 *, 4);
    dirZ = M2C_FIELD(pData, s16 *, 6);
    dirX = M2C_FIELD(pData, s16 *, 2);
    M2C_FIELD(pEm, s16 *, 0x74) = (s16) dirX;
    M2C_FIELD(pEm, s16 *, 0x76) = (s16) dirY;
    M2C_FIELD(pEm, s16 *, 0x78) = (s16) dirZ;
    M2C_FIELD(pSce, u8 **, 0x1C) = pData + 8;
    return 1;
}
