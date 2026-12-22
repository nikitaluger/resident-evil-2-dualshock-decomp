/* identical to fadeCdVolume in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK setCdVolume(s32);                         /* extern */
extern s32 gCdFadeTarget;

/* Fades CD audio volume: when arg0 is 0 it steps volume down from gCdFadeTarget to 0, otherwise it steps volume up from 0 to gCdFadeTarget, calling setCdVolume at each step. */ void fadeCdVolume(s32 fadeDown) {
    s32 var_s0;
    s32 var_s0_2;

    if (fadeDown == 0) {
        var_s0 = gCdFadeTarget;
        if (var_s0 >= 0) {
loop_2:
            setCdVolume(var_s0);
            var_s0 -= 1;
            if (var_s0 >= 0) {
                goto loop_2;
            }
        }
    } else {
        var_s0_2 = 0;
        do {
            setCdVolume(var_s0_2);
            var_s0_2 += 1;
        } while ((u32) gCdFadeTarget >= (u32) var_s0_2);
    }
}
