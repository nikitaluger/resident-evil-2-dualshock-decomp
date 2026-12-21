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
M2C_UNK updateAimLimbChain();                            /* extern */
M2C_UNK updateAimLimbPose(void *);                      /* extern */
M2C_UNK calcAidaJointMatrices(void *);                      /* extern */
extern s32 gStopFlags;
extern M2C_UNK Common_flg;

/**
 * Per-frame limb update installed as the player's before-draw callback by Player_set. It dispatches on
 * the character id: odd ids below 0xA run the aim-limb chain update, id 0xE rebuilds Ada's joint
 * matrices, and id 0xF builds the aim-limb pose when the common event flag is set.
 */
void updateAimLimb(void *pPl) {
    u8 id;

    if (gStopFlags >= 0) {
        id = M2C_FIELD(pPl, u8 *, 8);
        if ((id < 0xAU) && (id & 1)) {
            updateAimLimbChain();
            return;
        }
    }
    if (M2C_FIELD(pPl, u8 *, 8) == 0xE) {
        calcAidaJointMatrices(pPl);
    }
    if ((M2C_FIELD(pPl, u8 *, 8) == 0xF) && (isEventFlagSet((s32) &Common_flg, 0xFFU) != 0)) {
        updateAimLimbPose(pPl);
    }
}
