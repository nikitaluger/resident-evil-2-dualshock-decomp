extern u16 gPlayerFacingY;
s32 espCall(s32 arg0, s16 arg1, s32 arg2, s16 *arg3);

/**
 * Spawns ESP spark effects on an actor's part matrix for move-count states 1 and 3.
 * Each state emits two effects at a fixed local offset; state 3 adds a third
 * effect whose angle follows the player's facing.
 */
void spawnEffectsByMove1And3(u8 *actor) {
    s16 pos[3];
    s32 temp_s0;

    if (actor[0x14D] == 1) {
        s32 __repair_branch_temp_s0_0;

        __repair_branch_temp_s0_0 = *(s32 *)(actor + 0x198) + 0x7AC;
        pos[0] = 0x8A;
        pos[1] = 0x267;
        pos[2] = 8;
        espCall(0x030A0E00, 0, __repair_branch_temp_s0_0, pos);
        espCall(0x01000E00, 0, __repair_branch_temp_s0_0, pos);
    }
    if (actor[0x14D] == 3) {
        s32 __repair_branch_temp_s0_1;

        __repair_branch_temp_s0_1 = *(s32 *)(actor + 0x198) + 0x7AC;
        pos[0] = 0x15E;
        pos[1] = 0x28;
        pos[2] = -0xF;
        espCall(0x03080900, 0, __repair_branch_temp_s0_1, pos);
        espCall(0x03080900, 0, __repair_branch_temp_s0_1, pos);
        espCall(0x02000700, (s16)(gPlayerFacingY + 0x514), __repair_branch_temp_s0_1, pos);
    }
}
