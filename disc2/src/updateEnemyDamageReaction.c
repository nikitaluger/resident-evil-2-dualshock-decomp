/* identical to func_8003F778 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

M2C_UNK moveActorByVelocity(void *, M2C_UNK);
s32 advanceAnimationFrame(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK soundEffect(s32, void *);

/**
 * Per-frame handler for a short damage reaction. It picks one of two hit motions and a sideways
 * knockback velocity (alternating by bit 0 of the actor's action), plays the hit sound and locks the
 * neck flags; while the motion plays it moves the actor by that velocity and advances the animation,
 * and when the motion ends it clears the reaction flags and marks the action finished.
 */
void updateEnemyDamageReaction(void *pActor, M2C_UNK kan, M2C_UNK seq) {
    u8 state;

    state = M2C_FIELD(pActor, u8 *, 6);
    switch (state) {
    case 0:
        M2C_FIELD(pActor, u8 *, 6) = 1U;
        M2C_FIELD(pActor, s16 *, 0x148) = 0;
        M2C_FIELD(pActor, s32 *, 0x14C) = (s32) ((M2C_FIELD(pActor, u8 *, 5) & 1) + 0x30003);
        M2C_FIELD(pActor, s32 *, 0x144) = (s32) (((M2C_FIELD(pActor, u8 *, 5) & 1) * 0x190) - 0xC8);
        M2C_FIELD(pActor, u8 *, 0x1D3) = (u8) (M2C_FIELD(pActor, u8 *, 0x1D3) | 0x80);
        soundEffect((((M2C_FIELD(pActor, u8 *, 5) & 1) + 1) << 0x10) | 0x04000001, pActor + 0x38);
        M2C_FIELD(pActor, u8 *, 0x1C0) = (u8) (M2C_FIELD(pActor, u8 *, 0x1C0) | 0x12);
        M2C_FIELD(pActor, s32 *, 0) = (s32) (M2C_FIELD(pActor, s32 *, 0) & ~4);
    case 1:
        if (M2C_FIELD(pActor, u8 *, 0x14E) != 0) {
            moveActorByVelocity(pActor, 0);
        }
        M2C_FIELD(pActor, u8 *, 6) = (u8) (M2C_FIELD(pActor, u8 *, 6) + advanceAnimationFrame(pActor, kan, seq, 0x400));
        break;
    case 2:
        M2C_FIELD(pActor, s32 *, 4) = 1;
        M2C_FIELD(pActor, u8 *, 0x1D3) = 0U;
        M2C_FIELD(pActor, u8 *, 0x1C0) = (u8) (M2C_FIELD(pActor, u8 *, 0x1C0) & 0xED);
        M2C_FIELD(pActor, u16 *, 0x154) = (u16) (M2C_FIELD(pActor, u16 *, 0x154) | 2);
        return;
    default:
        return;
    }
}
