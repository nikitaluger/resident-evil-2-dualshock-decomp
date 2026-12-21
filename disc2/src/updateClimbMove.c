/* identical to func_80066BCC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
extern u16 gActorClimbFlag[];
s32 isqrt(s32 arg0);
void moveActorByVelocity(void *arg0, s32 arg1);
void turnTowardPoint(u8 *pEm, s32 Vec_x, s32 Vec_z, s32 Add_dir);
void playFootstepSound(s32 arg0, s32 arg1, u8 *arg2);
void advanceAnimationFrame(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Run one frame of a climbing actor's move phase: turn toward the climb target, move by velocity, play footstep sounds and set climb flags when the status bit is set, advance the animation frame, then return true when the actor has reached the climb target within 100 units. */ s32 updateClimbMove(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    s32 dx;
    s32 dz;

    turnTowardPoint(arg0, *(s16 *)(arg0 + 0x1C4), *(s16 *)(arg0 + 0x1C6), (1 - (((u16)*(u16 *)(arg0 + 0x144) >> 0xF) * 2)) * *(s16 *)(arg0 + 0x1D4));
    moveActorByVelocity(arg0, 0);
    temp_a1 = *(*(s32 **)(arg0 + 0x178));
    if (temp_a1 & 0x4000) {
        if (arg0[5] == 5) {
            playFootstepSound(1, (((u32)(temp_a1 & 0x2000) >> 0xD) * 3) + 4, arg0);
            gActorClimbFlag[0] |= 4;
        } else {
            playFootstepSound(0, (((u32)(temp_a1 & 0x2000) >> 0xD) * 3) + 4, arg0);
            gActorClimbFlag[0] |= 2;
        }
    }
    advanceAnimationFrame(arg0, arg1, arg2, 0x200);
    dx = *(s32 *)(arg0 + 0x38) - *(s16 *)(arg0 + 0x1C4);
    dz = *(s32 *)(arg0 + 0x40) - *(s16 *)(arg0 + 0x1C6);
    return isqrt((dx * dx) + (dz * dz)) < 0x64;
}
