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

M2C_UNK stageSoundEffect(M2C_UNK, M2C_UNK);            /* extern */
extern s32 gKeyTrigger;
extern s8 gStatusSubRoutine;

/**
 * Leaves the current status-screen sub-routine when Cross or Circle is pressed: plays menu sound
 * effect 0x04050000 and resets gStatusSubRoutine to 0, which returns the status screen to its main
 * handler.
 */
void statusScreenExitSubRoutine(void) {
    if (gKeyTrigger & 0x6000) {
        stageSoundEffect(0x04050000, 0);
        gStatusSubRoutine = 0;
    }
}
