typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x14E - 7];
    u8 f14E;
    u8 pad14F[0x180 - 0x14F];
    s32 f180;
    s32 f184;
} Obj62618;

void execActorMotionRoutine(void *arg0, s32 arg1, s32 arg2);
void updatePlayerFootMatrix(void *arg0, s32 arg1, s32 arg2);

/**
 * Per-frame player foot placement: runs the motion routine indexed by the work
 * field at +0x06, passing the two values at +0x180/+0x184, then rebuilds the
 * right foot's world matrix and corrects the player position from it unless a
 * motion is active and the foot flag at +0x14E is set.
 */
void updatePlayerFootPlacement(Obj62618 *pPlayer) {
    execActorMotionRoutine(pPlayer, pPlayer->f180, pPlayer->f184);
    if ((pPlayer->f6 != 0) || (pPlayer->f14E == 0)) {
        updatePlayerFootMatrix(pPlayer, 0, 1);
    }
}
