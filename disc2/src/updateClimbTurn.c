/* identical to func_80066AFC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
s32 getTurnDirection(u8 *arg0, s32 arg1, s32 arg2, s16 arg3);
void turnTowardPoint(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSound(s32 arg0, s32 arg1, u8 *arg2);
void advanceAnimationFrame(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Turns a climbing actor toward its target point and advances its animation; returns 1 once the facing is within the turn threshold.
 */
s32 updateClimbTurn(u8 *actor, s32 targetX, s32 targetZ) {
    s32 animFlags;

    if (getTurnDirection(actor, *(s16 *)(actor + 0x1C4), *(s16 *)(actor + 0x1C6), 0x15E) == 0) {
        return 1;
    }
    turnTowardPoint(actor, *(s16 *)(actor + 0x1C4), *(s16 *)(actor + 0x1C6), *(s16 *)(actor + 0x1D4));
    animFlags = *(*(s32 **)(actor + 0x178));
    if (animFlags & 0x4000) {
        playFootstepSound(0, (((u32)(animFlags & 0x2000) >> 0xD) * 3) + 4, actor);
        gActorClimbFlag[0] |= 2;
    }
    advanceAnimationFrame(actor, targetX, targetZ, 0x200);
    return 0;
}
