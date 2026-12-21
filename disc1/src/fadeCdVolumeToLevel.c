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
extern s32 gCdVolumeLevel;

/**
 * Fades the CD volume down to 0 or up to gCdVolumeLevel, calling setCdVolume each step.
 * When arg0 is 0, steps down from gCdVolumeLevel to 0; otherwise steps up from 0 to gCdVolumeLevel.
 */
void fadeCdVolumeToLevel(s32 fadeUp) {
    s32 vol;
    s32 vol2;

    if (fadeUp == 0) {
        vol = gCdVolumeLevel;
        if (vol >= 0) {
loop_2:
            setCdVolume(vol);
            vol -= 1;
            if (vol >= 0) {
                goto loop_2;
            }
        }
    } else {
        vol2 = 0;
        do {
            setCdVolume(vol2);
            vol2 += 1;
        } while ((u32)gCdVolumeLevel >= (u32)vol2);
    }
}
