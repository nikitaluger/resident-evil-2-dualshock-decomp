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
 * Per-frame update for an entity's attack action. It spawns the attack's ESP effects, drops the action
 * when the held item is gone, clears the attack state and starts vibration when the action reaches its
 * end, and plays the part's sound when its flag is set.
 */
void updateAttackActionEffects(void *pEntity) {
    s16 effectPos[3];
    s32 pEffectBase;
    s32 partFlags;
    s32 attackEndState;

    if (M2C_FIELD(pEntity, u8 *, 0x14D) == 1) {
        pEffectBase = M2C_FIELD(pEntity, s32 *, 0x198) + 0x7AC;
        effectPos[0] = 0x78;
        effectPos[1] = 0x4B0;
        effectPos[2] = 0;
        espCall(0x01002000, 0, pEffectBase, effectPos);
        espCall(0x020C1000, M2C_FIELD(pEntity, s16 *, 0x76), pEffectBase, effectPos);
        espCall(0x03081200, 0, pEffectBase, effectPos);
    }
    if ((M2C_FIELD(pEntity, u8 *, 0x14D) == 8) && (checkItemAvailable(M2C_FIELD(pEntity, u16 *, 0x10E) & 0xFFF) == 0)) {
        M2C_FIELD(pEntity, s16 *, 6) = 1;
        M2C_FIELD(pEntity, s32 *, 0x144) = 0;
        M2C_FIELD(pEntity, s16 *, 0x148) = 0;
    }
    attackEndState = 0xA;
    if (M2C_FIELD(pEntity, u8 *, 0x14C) == 0xC) {
        attackEndState = 9;
    }
    if (M2C_FIELD(pEntity, u8 *, 0x14D) == attackEndState) {
        clearEntityAttackState(pEntity);
        padVibSet0(3, 0);
        padVibSet1(5, 0x96, 0x11);
    }
    partFlags = *M2C_FIELD(pEntity, s32 **, 0x178);
    if (partFlags & 0x100000) {
        soundEffect((partFlags & 0xF0000) | 0x01000001, pEntity + 0x38);
    }
}


