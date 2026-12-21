/* identical to func_8005E2A0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * Initializes four part-swing animation work blocks on the actor's parts data with default angle
 * limits and cleared state, then enables each block's swing-active flags.
 */
/* Initializes four part-swing animation work blocks on the actor's parts data with default angle limits and cleared state, then enables each block's swing-active flags. */ void initPartSwingAnimation(void *actor) {
    void *partsWork;

    partsWork = M2C_FIELD(actor, M2C_UNK **, 0x198);
    M2C_FIELD(partsWork, s32 *, 0xA40) = -0x28;
    M2C_FIELD(partsWork, s32 *, 0xA44) = -0x170;
    M2C_FIELD(partsWork, s32 *, 0xAEC) = -0x30;
    M2C_FIELD(partsWork, s32 *, 0xAF0) = -0x20;
    M2C_FIELD(partsWork, s32 *, 0xB98) = -0x5B;
    M2C_FIELD(partsWork, s32 *, 0xB9C) = 0x61;
    M2C_FIELD(partsWork, s32 *, 0xC44) = -1;
    M2C_FIELD(partsWork, s32 *, 0xC48) = 0x7F;
    M2C_FIELD(partsWork, s32 *, 0xA48) = 0;
    M2C_FIELD(partsWork, s16 *, 0xAAC) = 0;
    M2C_FIELD(partsWork, s16 *, 0xAAE) = 0;
    M2C_FIELD(partsWork, s16 *, 0xA7E) = 0;
    M2C_FIELD(partsWork, s32 *, 0xAF4) = 0;
    M2C_FIELD(partsWork, s16 *, 0xB58) = 0;
    M2C_FIELD(partsWork, s16 *, 0xB5A) = 0;
    M2C_FIELD(partsWork, s16 *, 0xB2A) = 0;
    M2C_FIELD(partsWork, s32 *, 0xBA0) = 0;
    M2C_FIELD(partsWork, s16 *, 0xC04) = 0;
    M2C_FIELD(partsWork, s16 *, 0xC06) = 0;
    M2C_FIELD(partsWork, s16 *, 0xBD6) = 0;
    M2C_FIELD(partsWork, s32 *, 0xC4C) = 0;
    M2C_FIELD(partsWork, s16 *, 0xCB0) = 0;
    M2C_FIELD(partsWork, s16 *, 0xCB2) = 0;
    M2C_FIELD(partsWork, s16 *, 0xC82) = 0;
    M2C_FIELD(partsWork, s32 *, 0xA14) = (s32) (M2C_FIELD(partsWork, s32 *, 0xA14) | 0x41);
    M2C_FIELD(partsWork, s32 *, 0xAC0) = (s32) (M2C_FIELD(partsWork, s32 *, 0xAC0) | 0x41);
    M2C_FIELD(partsWork, s32 *, 0xB6C) = (s32) (M2C_FIELD(partsWork, s32 *, 0xB6C) | 0x41);
    M2C_FIELD(partsWork, s32 *, 0xC18) = (s32) (M2C_FIELD(partsWork, s32 *, 0xC18) | 0x41);
}
