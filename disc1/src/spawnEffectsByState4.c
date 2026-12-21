/* identical to spawnEffectsByState3 (matched), with its names changed by decompdecomp */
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

void espResetWeaponPartState(void *); /* matched callee */
M2C_UNK espCall(M2C_UNK, s16, s32, s16 *);    /* extern */
M2C_UNK padVibSet0(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK padVibSet1(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK stageSoundEffect(s32, void *);                 /* extern */
s32 checkEquippedItemUsable(s32);                             /* extern */

/**
 * Per-frame ESP effect handler for a player weapon action (duplicate of spawnEffectsByState3 for
 * another dispatch entry). It spawns the state-1 muzzle effect burst at the weapon part's work matrix,
 * clears the player's motion state when the equipped item becomes unusable, and at the end of the
 * action resets the weapon part animation and plays a short controller vibration; sequence flags also
 * trigger a staged sound effect.
 */
void spawnEffectsByState4(void *pWork) {
    s16 effectPos[3];
    s32 pWeaponMtx;
    s32 seqFlags;
    s32 endState;

    if (M2C_FIELD(pWork, u8 *, 0x14D) == 1) {
        pWeaponMtx = M2C_FIELD(pWork, s32 *, 0x198) + 0x7AC;
        effectPos[0] = 0x78;
        effectPos[1] = 0x4B0;
        effectPos[2] = 0;
        espCall(0x01002000, 0, pWeaponMtx, effectPos);
        espCall(0x020C1000, M2C_FIELD(pWork, s16 *, 0x76), pWeaponMtx, effectPos);
        espCall(0x03081200, 0, pWeaponMtx, effectPos);
    }
    if ((M2C_FIELD(pWork, u8 *, 0x14D) == 8) && (checkEquippedItemUsable(M2C_FIELD(pWork, u16 *, 0x10E) & 0xFFF) == 0)) {
        M2C_FIELD(pWork, s16 *, 6) = 1;
        M2C_FIELD(pWork, s32 *, 0x144) = 0;
        M2C_FIELD(pWork, s16 *, 0x148) = 0;
    }
    endState = 0xA;
    if (M2C_FIELD(pWork, u8 *, 0x14C) == 0xC) {
        endState = 9;
    }
    if (M2C_FIELD(pWork, u8 *, 0x14D) == endState) {
        espResetWeaponPartState(pWork);
        padVibSet0(3, 0);
        padVibSet1(5, 0x96, 0x11);
    }
    seqFlags = *M2C_FIELD(pWork, s32 **, 0x178);
    if (seqFlags & 0x100000) {
        stageSoundEffect((seqFlags & 0xF0000) | 0x01000001, pWork + 0x38);
    }
}


