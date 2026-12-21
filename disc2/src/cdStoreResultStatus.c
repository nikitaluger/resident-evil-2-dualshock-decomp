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
extern s8 cdStatusPlaying[];
extern s8 cdStatusSeeking;
extern s8 cdStatusReading;
extern s8 gCdDriveMotorOn;

void cdStoreResultStatus(u8 *arg0) {
    cdStatusPlaying[0] = (s8) ((u8) *arg0 >> 7);
    cdStatusSeeking = ((u8) *arg0 >> 6) & 1;
    cdStatusReading = ((u8) *arg0 >> 5) & 1;
    gCdDriveMotorOn = ((u8) *arg0 >> 1) & 1;
    copy8(&cdStatusPlaying[0] - 0x24, arg0);
}
