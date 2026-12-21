typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x14E - 7];
    u8 f14E;
    u8 pad14F[0x180 - 0x14F];
    s32 f180;
    s32 f184;
} Obj62618;

void runPlayerRoutine(void *arg0, s32 arg1, s32 arg2);
void footSetPlayer(void *arg0, s32 arg1, s32 arg2);

/**
 * Per-frame player update: runs the state callback selected by the object's
 * state byte f6, handing it the words at 0x180/0x184, then re-anchors the
 * player's feet with footSetPlayer in mode 0 unless the state byte is zero
 * and the flag at 0x14E is set.
 */
void updatePlayerFootPlacement(Obj62618 *pPlayer) {
    runPlayerRoutine(pPlayer, pPlayer->f180, pPlayer->f184);
    if ((pPlayer->f6 != 0) || (pPlayer->f14E == 0)) {
        footSetPlayer(pPlayer, 0, 1);
    }
}
