/* identical to func_8008BC3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK copy8(s8 *, u8 *);                  /* extern */
extern s8 sCdPlaying[];
extern s8 sCdSeeking;
extern s8 sCdReading;
extern s8 sCdMotorOn;

/**
 * Stores CD status flag bits (playing/seeking/reading/motor on) from the status byte and copies the
 * 8-byte raw status block into the CD work area.
 */
void cdStoreResultStatus(u8 *status) {
    sCdPlaying[0] = (s8) ((u8) *status >> 7);
    sCdSeeking = ((u8) *status >> 6) & 1;
    sCdReading = ((u8) *status >> 5) & 1;
    sCdMotorOn = ((u8) *status >> 1) & 1;
    copy8(&sCdPlaying[0] - 0x24, status);
}
