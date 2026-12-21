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

s32 isEventFlagSet(s32, u32); /* matched callee */
M2C_UNK updateAimLimbPose(s32);                         /* extern */
extern M2C_UNK Common_flg;

/**
 * Updates an actor's aim-limb pose only while common event flag 0xFF is set; otherwise does nothing.
 * The flag check goes through the shared event-flag reader.
 */
void updateAimLimbPoseIfFlag(s32 actor) {
    if (isEventFlagSet((s32) &Common_flg, 0xFFU) != 0) {
        updateAimLimbPose(actor);
    }
}
