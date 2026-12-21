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

M2C_UNK setFadeMode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK setFadeEntry(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern s32 gGameStatusFlags;

/**
 * Called from sceneEventInit: when the fade-request bit (0x80000) is set in gGameStatusFlags, it switches
 * the fade to mode 0x102 and configures the fade entry parameters.
 */
void updateFadeStatus(void) {
    if (gGameStatusFlags & 0x80000) {
        setFadeMode(0x102, -0x8000, 2, 7);
        setFadeEntry(2, 0x800, 0, 0);
    }
}
