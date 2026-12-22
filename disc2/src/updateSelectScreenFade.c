/* identical to updateSelectScreenFade in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK fadeSet(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fadeAdjust(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 fadeGetStatus(M2C_UNK);                         /* extern */
extern M2C_UNK gSelectCameraData;

/**
 * Drives the select-screen fade. Once the running fade reports finished, it starts a new screen fade,
 * adjusts its brightness and colour, and sets the select camera data field at offset 0x40 to mode 5.
 */
void updateSelectScreenFade(void) {
    if (fadeGetStatus(0) != 0) {
        fadeSet(0x200, 0, 7, 1);
        fadeAdjust(0, 0x7FFF, 0xFFFFFF, 0);
        M2C_FIELD(&gSelectCameraData, s8 *, 0x40) = 5;
    }
}
