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

extern s16 gSceWorkVars;

/**
 * Assigns a scenario work variable from the script stream: byte 1 of the stream is the variable number
 * and the following s16 is the value; the stream pointer advances by 4. Returns 1.
 */
s32 sceSetWorkVar(void *pSce) {
    u8 varNo;
    s32 setVal;
    u8 *pData;

    pData = M2C_FIELD(pSce, u8 **, 0x1C);
    varNo = pData[1];
    setVal = M2C_FIELD(pData, s16 *, 2);
    M2C_FIELD(pSce, u8 **, 0x1C) = pData + 4;
    M2C_FIELD((s8 *) &gSceWorkVars, s16 *, varNo * 2) = (s16) setVal;
    return 1;
}
