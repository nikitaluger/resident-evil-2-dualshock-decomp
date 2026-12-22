/* identical to func_80091280 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/**
 * Builds a GPU draw-mask (GP0 E6) packet, enabling mask checking and/or mask-bit setting based on the
 * given flags.
 */
void setDrawMask(void *pkt, s32 checkMask, s32 setMask) {
    s32 cmd;

    M2C_FIELD(pkt, s8 *, 3) = 2;
    cmd = 0xE6000000;
    if (checkMask != 0) {
        cmd = 0xE6000002;
    }
    if (setMask != 0) {
        cmd |= 1;
    }
    M2C_FIELD(pkt, s32 *, 4) = cmd;
    M2C_FIELD(pkt, s32 *, 8) = 0;
}
