s32 updateMotionSequence(u8 *, s32, s32, s32);
void footSetPlayer(u8 *, s32, s32);
void padVibSet0(s32, s32);
void padVibSet1(s32, s32, s32);
void padVibFadeSet(s32, s32, s32, s32);
void stageSoundEffect(s32, void *);

/**
 * Player action routine for a motion sequence, driven by player->state6: state 0 sets up the sequence
 * (sound, vibration, flags), state 1 advances it every frame, and state 2 finishes by setting the next
 * action id. Foot placement is refreshed on every call unless the player suppresses it.
 */
void plMotionActionUpdate(u8 *player, s32 work, s32 motionSeq) {
    s32 state;

    state = player[6];
    if (state == 1) {
        goto block_7;
    }
    if (state < 2) {
        if (state == 0) {
            goto init;
        }
        goto end;
    }
    if (state == 2) {
        goto case2;
    }
    goto end;

init:
    *(s32 *)(player + 0x14C) = 0x70002;
    player[6] = 1;
    *(s32 *)(player + 0x144) = 0;
    *(s16 *)(player + 0x148) = 0;
    player[0x1D3] |= 0x80;
    stageSoundEffect(0x04030001, player + 0x38);
    player[0x1C0] = 1;
    padVibSet0(3, 0);
    padVibSet1(8, 0xC8, 0);
    padVibFadeSet(0x5A, 0xC8, 0, 8);

block_7:
    player[6] += updateMotionSequence(player, work, motionSeq, 0x200);
    goto end;

case2:
    *(s32 *)(player + 4) = 7;

end:
    if (player[0x14E] == 0) {
        footSetPlayer(player, 0, 1);
    }
}
