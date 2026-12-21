/* identical to func_800627DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Runs an enemy's turn-to-target motion state machine each frame: state 2 turns while the frame counter counts down, state 3 marks the turn complete; motion and target flags can force an immediate completion. */ void updateEnemyTurnMotion(u8 *work) {
    u8 *target;
    u8 cnt;

    target = *(u8 **)(work + 0x1B4);
    if (target[0x1D3] != 0) {
        *(s16 *)(work + 6) = 3;
        return;
    }
    if (*(s16 *)(target + 0x156) < 0) {
        *(s16 *)(work + 6) = 3;
        return;
    }
    if (!(*(u16 *)(target + 0x10E) & 0x2000)) {
        cnt = work[0x16B] - 1;
        work[0x16B] = cnt;
        if ((s8)cnt >= 0) {
            *(s16 *)(work + 6) = 2;
            return;
        }
        *(s16 *)(work + 6) = 2;
        work[0x16B] = 0xD;
        return;
    }
    if ((*(u16 *)(work + 0x10E) & 1) && (*(u16 *)(work + 0x154) & 0x2000)) {
        cnt = work[0x16B] - 1;
        work[0x16B] = cnt;
        if ((s8)cnt >= 0) {
            *(s16 *)(work + 6) = 2;
            return;
        }
        *(s16 *)(work + 6) = 2;
        work[0x16B] = 0xD;
        return;
    }
    if ((*(s16 *)(target + 0x156) < 0) || (*(u16 *)(target + 0x10E) & 0x2000)) {
        *(s16 *)(work + 6) = 3;
    }
}
