/* identical to func_80045090 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_80044F44 (matched), with its names changed by decompdecomp */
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

void clearEntityAttackState(void *); /* matched callee */
M2C_UNK espCall(M2C_UNK, s16, s32, s16 *);    /* extern */
M2C_UNK padVibSet0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK padVibSet1(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK soundEffect(s32, void *);                 /* extern */
s32 checkItemAvailable(s32);                             /* extern */

/**
 * Handles animation-frame-triggered entity effects: spawns particle effects on frame 1, clears motion
 * on frame 8 when a condition is met, triggers a state event on a late frame, and emits a sound/event
 * flagged by the current animation frame data.
 */
void SpawnFrameTriggeredEffects(void *entity) {
    s16 sp10[3];
    s32 temp_s0;
    s32 temp_v1;
    s32 var_a0;

    if (M2C_FIELD(entity, u8 *, 0x14D) == 1) {
        temp_s0 = M2C_FIELD(entity, s32 *, 0x198) + 0x7AC;
        sp10[0] = 0x78;
        sp10[1] = 0x4B0;
        sp10[2] = 0;
        espCall(0x01002000, 0, temp_s0, sp10);
        espCall(0x020C1000, M2C_FIELD(entity, s16 *, 0x76), temp_s0, sp10);
        espCall(0x03081200, 0, temp_s0, sp10);
    }
    if ((M2C_FIELD(entity, u8 *, 0x14D) == 8) && (checkItemAvailable(M2C_FIELD(entity, u16 *, 0x10E) & 0xFFF) == 0)) {
        M2C_FIELD(entity, s16 *, 6) = 1;
        M2C_FIELD(entity, s32 *, 0x144) = 0;
        M2C_FIELD(entity, s16 *, 0x148) = 0;
    }
    var_a0 = 0xA;
    if (M2C_FIELD(entity, u8 *, 0x14C) == 0xC) {
        var_a0 = 9;
    }
    if (M2C_FIELD(entity, u8 *, 0x14D) == var_a0) {
        clearEntityAttackState(entity);
        padVibSet0(3, 0);
        padVibSet1(5, 0x96, 0x11);
    }
    temp_v1 = *M2C_FIELD(entity, s32 **, 0x178);
    if (temp_v1 & 0x100000) {
        soundEffect((temp_v1 & 0xF0000) | 0x01000001, entity + 0x38);
    }
}


