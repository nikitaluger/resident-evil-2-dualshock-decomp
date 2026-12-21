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

void mem_cpy(u8 *, u8 *, s32); /* matched callee */
extern void *gCurrentRoom;
extern s16 gCutNo;
extern s8 gPlightFlag;
extern u8 Plight_cnt;
extern u8 Plight_bak;

/**
 * Restores the current cut's lighting data from the player-light backup, then clears the gun-light
 * state once it has been active for at least two frames. Gun_light_set modifies the cut lighting and
 * saves the original values in Plight_bak, so this undoes that change when the gun light is switched
 * off.
 */
void gunLightReset(void) {
    mem_cpy(M2C_FIELD(gCurrentRoom, s32 *, 0x2C) + (gCutNo * 0x28), &Plight_bak, 0x28);
    if ((u8) Plight_cnt >= 2U) {
        gPlightFlag = 0;
        Plight_cnt = 0;
    }
}
