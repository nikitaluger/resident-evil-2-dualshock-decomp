/* identical to func_80058090 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s32 gCdFadeTarget;

typedef struct {
    char pad0[0x1C];
    void *m1C;
} Rec_func_80058090_arg0;

/**
 * SCE command that sets the CD fade target from the script byte when it is below 0x80, then advances the script data pointer.
 */
s32 sceSetCdFadeTarget(void *arg0) {
    u8 target;

    target = M2C_FIELD((((Rec_func_80058090_arg0 *) arg0)->m1C), u8 *, 1);
    if (target < 0x80U) {
        gCdFadeTarget = (s32) target;
    }
    (((Rec_func_80058090_arg0 *) arg0)->m1C) = (void *) ((((Rec_func_80058090_arg0 *) arg0)->m1C) + 2);
    return 1;
}
