s32 espCall(s32, s16, s32, s16 *);    /* extern */
extern u16 gPlayerFacingY;

/**
 * Spawns ESP spark effects on an actor's part matrix for move-count states 1 and 4.
 * Each state emits two effects at a fixed local offset; state 4 adds a third
 * effect whose angle follows the player's facing.
 */
void spawnEffectsByMove1And4(u8 *actor) {
    s16 pos[3];
    s32 temp_s0;

    if (actor[0x14D] == 1) {
        s32 __repair_branch_temp_s0_0;

        __repair_branch_temp_s0_0 = *(s32 *)(actor + 0x198) + 0x7AC;
        pos[0] = 0x6E;
        pos[1] = 0x29E;
        pos[2] = -0xA;
        espCall(0x030A1400, 0, __repair_branch_temp_s0_0, pos);
        espCall(0x01001D00, 0, __repair_branch_temp_s0_0, pos);
    }
    if (actor[0x14D] == 4) {
        s32 __repair_branch_temp_s0_1;

        __repair_branch_temp_s0_1 = *(s32 *)(actor + 0x198) + 0x7AC;
        pos[0] = 0x14A;
        pos[1] = 0x32;
        pos[2] = 0;
        espCall(0x03080900, 0, __repair_branch_temp_s0_1, pos);
        espCall(0x03080900, 0, __repair_branch_temp_s0_1, pos);
        espCall(0x02000900, (s16)(gPlayerFacingY + 0x694), __repair_branch_temp_s0_1, pos);
    }
}
