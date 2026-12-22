/* identical to func_80054210 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Pops one subroutine level from the SCE script interpreter: decrements the nesting depth, restores
 * the saved instruction pointer, and recomputes the current block pointer. Returns 1.
 */
s32 execSceSubReturn(void *sceWork) {
    u8 depth;

    depth = M2C_FIELD(sceWork, u8 *, 2) - 1;
    M2C_FIELD(sceWork, u8 *, 2) = depth;
    M2C_FIELD(sceWork, s32 *, 0x1C) = (s32) M2C_FIELD((((s8) depth * 4) + sceWork), s32 *, 0x144);
    M2C_FIELD(sceWork, M2C_UNK **, 0x140) = (void *) (sceWork + (((s8) depth << 5) + 0xC0) + ((M2C_FIELD((sceWork + (s8) depth), s8 *, 4) * 4) + 4));
    return 1;
}
