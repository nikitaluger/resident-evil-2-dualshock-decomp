/* identical to func_8009123C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 makeDrawOffset(s16, s16);                        /* extern */

/**
 * Writes a three-word GPU drawing-offset packet: the command byte 2 into the tag byte, the E5h offset
 * word built from the x/y pair by makeDrawOffset, then a zero word that ends the packet. It is the
 * offset step of the Psy-Q SetDrawEnv sequence.
 */
void putDrawEnvOffset(void *envPacket, void *xyPair) {
    M2C_FIELD(envPacket, s8 *, 3) = 2;
    M2C_FIELD(envPacket, s32 *, 4) = makeDrawOffset(M2C_FIELD(xyPair, s16 *, 0), M2C_FIELD(xyPair, s16 *, 2));
    M2C_FIELD(envPacket, s32 *, 8) = 0;
}
