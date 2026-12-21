struct SWalkMot {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SWalkMot walk_mot;
extern s32 gGameStatusFlags[];
void moveByFacingXZ(u8 *arg0, s32 arg1);
void updateMotionVelocity(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void updateMotionSequence(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void playFootstepSE(s32 arg0, s32 arg1, u8 *arg2);
s32 Rnd(void);
void espCall(s32 arg0, s16 arg1, void *arg2, s16 *arg3);

/**
 * Updates a walking actor each frame: it initializes the walk motion and speed on the first call,
 * drives the motion velocity and sequence, plays footstep sounds and spawns foot-dust ESP particles,
 * damps the speed when the actor is below the floor, then moves the actor along its facing direction.
 */
void plMoveWalkCommon(u8 *arg0) {
    struct SWalkMot walkMot;
    s16 espPos[3];
    s32 moveFlags;
    s32 motSpeed;
    s32 statusTmp;
    u8 state;
    u8 *pSinParts;
    u8 *pSinParts2;

    walkMot = walk_mot;
    state = arg0[6];
    if (state != 0) {
        if (state == 1) {
            goto block_4;
        }
        goto block_end;
    }
    motSpeed = ((s16 *)(&walkMot))[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    *(s32 *)(arg0 + 0x14C) = motSpeed + 0x70000;
    statusTmp = gGameStatusFlags[0] & ~0x80;
    statusTmp &= ~0x40;
    gGameStatusFlags[0] = statusTmp;
    {
        extern u16 D_800CFBF4[];
        u16 f_tmp;
        f_tmp = Room_player_flg[0];
        D_800CFBF4[1] = f_tmp | 2;
    }
block_4:
    updateMotionVelocity(arg0, *(u8 **)(arg0 + 0x180), *(u8 **)(arg0 + 0x184), 0);
    updateMotionSequence(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
    moveFlags = *(*(s32 **)(arg0 + 0x178));
    if (moveFlags & 0x4000) {
        playFootstepSE(0, (((u32)(moveFlags & 0x2000)) >> 0xD) * 3 + 4, arg0);
        Room_player_flg[0] |= 2;
    }
    if ((*(s16 *)(arg0 + 0x10C) != 0) && (*(u8 *)(arg0 + 0x14D) & 1)) {
        pSinParts = *(u8 **)(arg0 + 0x198);
        espPos[0] = 0;
        espPos[1] = 0x12C;
        espPos[2] = 0;
        if (*(s16 *)(arg0 + 0x10C) < (*(s32 *)(pSinParts + 0x7C4) + 0x12C)) {
            espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, *(s16 *)(arg0 + 0x76), pSinParts + 0x7AC, espPos);
        }
        pSinParts2 = *(u8 **)(arg0 + 0x198);
        if (*(s16 *)(arg0 + 0x10C) < (*(s32 *)(pSinParts2 + 0x9C8) + 0x12C)) {
            espCall(((Rnd() * 4) + 0x60C) | 0x1A000000, *(s16 *)(arg0 + 0x76), pSinParts2 + 0x9B0, espPos);
        }
    }
block_end:
    if (*(s16 *)(arg0 + 0x10C) < (*(s16 *)(arg0 + 0x1C2) - 0x1F4)) {
        *(u16 *)(arg0 + 0x144) = *(u16 *)(arg0 + 0x144) - ((s16)(*(u16 *)(arg0 + 0x144)) / 3);
    }
    moveByFacingXZ(arg0, 0);
}
