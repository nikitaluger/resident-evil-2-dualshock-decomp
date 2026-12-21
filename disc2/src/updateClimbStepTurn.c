/* identical to func_80066D24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Turns the climbing actor toward the ledge target angle each frame; when the
 * animation frame flags a footstep (bit 0x4000), plays the footstep sound for
 * the foot indicated by bit 0x2000 and sets the climb-step flag. Returns 1
 * when the turn is finished, 0 while still turning. */
extern u16 gActorClimbFlag[];

void stepTurnTowardAngle(u8 *arg0, s16 arg1, s16 arg2);
s32 getTurnStepTowardAngle(void *pEm, s32 Dir, s32 Add_dir);
u32 advanceAnimationFrame(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSound(s32 arg0, s32 arg1, u8 *arg2);

s32 updateClimbStepTurn(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;

    if (getTurnStepTowardAngle(arg0, *(s16 *)(arg0 + 0x1C4), 0x80) == 0) {
        return 1;
    }
    stepTurnTowardAngle(arg0, *(s16 *)(arg0 + 0x1C4), *(s16 *)(arg0 + 0x1C6));
    temp_v1 = *(*(s32 **)(arg0 + 0x178));
    if (temp_v1 & 0x4000) {
        playFootstepSound(0, (((u32)(temp_v1 & 0x2000) >> 0xD) * 3) + 4, arg0);
        gActorClimbFlag[0] |= 2;
    }
    advanceAnimationFrame(arg0, arg1, arg2, 0x200);
    return 0;
}
