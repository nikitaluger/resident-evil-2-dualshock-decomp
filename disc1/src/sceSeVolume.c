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

extern u8 Volume_Se_bak[];
extern u8 Volume_Se;

/**
 * Scene command that temporarily scales the SE volume: the first call saves
 * the current SE volume and multiplies it by the command byte (a percentage);
 * the next call restores the saved volume. The command pointer then advances
 * by two bytes. Returns 1.
 */
s32 sceSeVolume(SceCmdStream *pSce) {
    if ((Volume_Se_bak[0] & 0xFF) == 0xFF) {
        Volume_Se_bak[0] = Volume_Se;
        Volume_Se = (Volume_Se * pSce->Data[1]) / 100;
    } else {
        Volume_Se = Volume_Se_bak[0];
        Volume_Se_bak[0] = 0xFF;
    }
    pSce->Data = pSce->Data + 2;
    return 1;
}
