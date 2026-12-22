/* identical to func_80086CE0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 cdAudioInit();                                /* extern */
M2C_UNK cdResetCallbacks();                            /* extern */
s32 cdInit();                                /* extern */

/**
 * Initializes the CD subsystem according to mode: mode 2 resets CD callbacks/handler only, other modes
 * run cdInit, and mode 1 also initializes CD audio. Returns 1 on success or 0 on failure.
 */
s32 initCdByMode(s32 mode) {
    if (mode == 2) {
        cdResetCallbacks();
        return 1;
    }
    if (cdInit() != 0) {
        return 0;
    }
    if (mode == 1) {
        if (cdAudioInit() != 0) {
            return 0;
        }
    }
    return 1;
}
