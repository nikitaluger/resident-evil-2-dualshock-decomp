/* identical to func_8003FF3C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 advanceAnimationFrame(u8 *, s32, s32, s32);
void updatePlayerFootMatrix(u8 *, s32, s32);
void padVibSet0(s32, s32);
void padVibSet1(s32, s32, s32);
void padVibFadeSet(s32, s32, s32, s32);
void soundEffect(s32, void *);

/**
 * Scripted player-motion action update: the first frame starts motion sequence 0x70002, plays its
 * sound, sets the action flags and starts controller vibration, then each frame advances the
 * animation. Once the sequence is done it switches the player to action 7, and it refreshes the
 * player's foot matrix while player+0x14E is clear.
 */
void plMotionActionUpdate(u8 *player, s32 arg1, s32 arg2) {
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
    *(s32 *)(player + 0x14C) = 0x70002;
    player[6] = 1;
    *(s32 *)(player + 0x144) = 0;
    *(s16 *)(player + 0x148) = 0;
    player[0x1D3] |= 0x80;
    soundEffect(0x04030001, player + 0x38);
    player[0x1C0] = 1;
    padVibSet0(3, 0);
    padVibSet1(8, 0xC8, 0);
    padVibFadeSet(0x5A, 0xC8, 0, 8);

block_7:
    player[6] += advanceAnimationFrame(player, arg1, arg2, 0x200);
    goto end;

case2:
    *(s32 *)(player + 4) = 7;

end:
    if (player[0x14E] == 0) {
        updatePlayerFootMatrix(player, 0, 1);
    }
}
