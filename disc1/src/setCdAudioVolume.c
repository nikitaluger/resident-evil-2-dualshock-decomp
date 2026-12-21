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

extern s8 *gCdReg0;
extern u8 *gCdReg1;
extern u8 *gCdReg2;
extern u8 *gCdReg3;

/**
 * Programs the CD-ROM audio mixer from a 4-byte volume block: CD left/right
 * volumes in register bank 2, XA left/right in bank 3, then applies the new
 * levels. Each byte is one channel volume.
 */
s32 setCdAudioVolume(u8 *volume) {
    *gCdReg0 = 2;
    *gCdReg2 = volume[0];
    *gCdReg3 = volume[1];
    *gCdReg0 = 3;
    *gCdReg1 = volume[2];
    *gCdReg2 = volume[3];
    *gCdReg3 = 0x20;
    return 0;
}
