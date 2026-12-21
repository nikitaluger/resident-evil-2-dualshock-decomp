s32 espCall(s32 arg0, s16 arg1, s32 arg2, s16 *arg3);
extern u16 gPlayerFacingY;

/**
 * Spawns ESP spark effects on an actor at specific frames of its current move:
 * frames 1/4/7 emit two effects at one offset, frames 3/6/10 emit two more at
 * another offset plus one aimed by the player's direction. All are placed
 * relative to the actor's part matrix.
 */
void spawnEffectsByMoveCnt(u8 *actor) {
    s16 pos[3];
    s32 temp_s0;
    u8 moveCnt;

    moveCnt = actor[0x14D];
    if ((moveCnt == 1) || (moveCnt == 4) || (moveCnt == 7)) {
        s32 mat;

        mat = *(s32 *)(actor + 0x198) + 0x7AC;
        pos[0] = 0x78;
        pos[1] = 0x258;
        pos[2] = -0x8A;
        espCall(0x030A0D00, 0, mat, pos);
        espCall(0x01000D00, 0, mat, pos);
    }
    if ((actor[0x14D] == 3) || (actor[0x14D] == 6) || (actor[0x14D] == 0xA)) {
        s32 mat;

        mat = *(s32 *)(actor + 0x198) + 0x7AC;
        pos[0] = 0xA0;
        pos[1] = 0xC8;
        pos[2] = 0x3C;
        espCall(0x03080900, 0, mat, pos);
        espCall(0x03080900, 0, mat, pos);
        espCall(0x02000700, (s16)(gPlayerFacingY + 0x514), mat, pos);
    }
}
