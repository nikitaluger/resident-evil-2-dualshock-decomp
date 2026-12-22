/* identical to func_800912AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 makeDrawMode(M2C_UNK, M2C_UNK, s32);           /* extern */
s32 makeTextureWindow(s32);                             /* extern */

/**
 * Builds a 3-word GPU packet: marks it as a 2-word payload, then fills the draw-mode word from the
 * first three parameters and the texture-window word from the last.
 */
void setDrawMode(void *packet, M2C_UNK arg1, M2C_UNK arg2, s32 arg3, s32 arg4) {
    M2C_FIELD(packet, s8 *, 3) = 2;
    M2C_FIELD(packet, s32 *, 4) = makeDrawMode(arg1, arg2, arg3 & 0xFFFF);
    M2C_FIELD(packet, s32 *, 8) = makeTextureWindow(arg4);
}
