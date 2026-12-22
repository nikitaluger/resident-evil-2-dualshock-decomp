/* identical to requestCdXaStop in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK fadeCdVolume(M2C_UNK);                     /* extern */
M2C_UNK setSpuCdExtReverbMix(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
extern s8 gCdXaRtnNo;

/**
 * Requests a CD-XA stop: mutes the CD audio path by clearing the external reverb mix and fading the
 * volume to zero, then advances the XA state to 3 so the next state update runs the actual CD stop
 * handler.
 */
void requestCdXaStop(void) {
    setSpuCdExtReverbMix(0, 0, 0);
    fadeCdVolume(0);
    gCdXaRtnNo = 3;
}
