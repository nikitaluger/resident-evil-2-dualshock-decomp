extern s32 gSysFlag[];
u32 advanceAnimationFrame(u8 *player, u32 kanTable, u32 seqTable, u32 lateFlag);
void enemySeRequest(s32 seNo, u8 *player);
void updatePlayerFootMatrix(u8 *player, u32 mode, u32 footNo);

/**
 * Scripted player-motion action update.  On the first frame it starts motion
 * sequence 0x70002, clears the motion work fields, sets the motion flags,
 * requests sound effect 3 and raises a system flag; each frame then advances
 * the animation, switches the player to action 7 once the sequence ends, and
 * refreshes the foot matrix while player+0x14E is clear.
 */
void updatePlayerMotionAction(u8 *player, u32 kanTable, u32 seqTable) {
    s32 motionState;

    motionState = player[6];
    if (motionState == 1) {
        goto block_7;
    }
    if (motionState < 2) {
        if (motionState == 0) {
            goto init;
        }
        goto end;
    }
    if (motionState == 2) {
        goto case2;
    }
    goto end;

init:
    *(s32 *)(player + 0x14C) = 0x70002; /* motion sequence to play */
    player[6] = 1;
    *(s32 *)(player + 0x144) = 0;
    *(s16 *)(player + 0x148) = 0;
    player[0x1C0] = 1;
    player[0x1D3] |= 0x80;
    enemySeRequest(3, player);
    *(gSysFlag + 0) |= 0x04000000;

block_7:
    player[6] += advanceAnimationFrame(player, kanTable, seqTable, 0x200);
    goto end;

case2:
    *(s32 *)(player + 4) = 7; /* hand control back to the dispatcher */

end:
    if (player[0x14E] == 0) {
        updatePlayerFootMatrix(player, 0, 1);
    }
}
