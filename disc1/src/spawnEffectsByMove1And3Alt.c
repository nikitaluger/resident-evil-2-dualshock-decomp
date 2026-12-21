s32 espCall(s32, s16, s32, s16 *);    /* extern */
extern u16 gPlayerFacingY;

/**
 * Alternate ESP effect spawner for a neighbouring player-move table entry: at
 * move-count states 1 and 3 it emits the same effect pairs as spawnEffectsByMove1And3,
 * but state 3 uses a different local offset and its third effect follows the player's facing.
 */
void spawnEffectsByMove1And3Alt(u8 *actor) {
    s16 pos[3];

    if (actor[0x14D] == 1) {
        s32 mat;
        mat = *(s32 *)(actor + 0x198) + 0x7AC;
        pos[0] = 0x8A;
        pos[1] = 0x267;
        pos[2] = 8;
        espCall(0x030A0E00, 0, mat, pos);
        espCall(0x01000E00, 0, mat, pos);
    }
    if (actor[0x14D] == 3) {
        s32 mat;
        mat = *(s32 *)(actor + 0x198) + 0x7AC;
        pos[0] = 0xA0;
        pos[1] = 0xC8;
        pos[2] = 0x3C;
        espCall(0x03080900, 0, mat, pos);
        espCall(0x03080900, 0, mat, pos);
        espCall(0x02000700, (s16) (gPlayerFacingY + 0x514), mat, pos);
    }
}
