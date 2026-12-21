/* identical to func_800444E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 espCall(s32 arg0, s16 arg1, s32 arg2, s16 *arg3);    /* extern */
extern u16 gPlayerCdirY;

/**
 * Spawn ESP particle effects from an enemy work struct: when its state field is 1 or 4 it
 * plays one-shot spark effects at a position derived from a pointer field, using the
 * player's facing angle for the state-4 variant.
 */
void spawnEnemyFrameEspEffects2(void *arg0) {
    s16 sp10[3];
    s32 temp_s0;

    if (((u8 *)arg0)[0x14D] == 1) {
s32 __repair_branch_temp_s0_0;

        __repair_branch_temp_s0_0 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x6E;
        sp10[1] = 0x29E;
        sp10[2] = -0xA;
        espCall(0x030A1400, 0, __repair_branch_temp_s0_0, sp10);
        espCall(0x01001D00, 0, __repair_branch_temp_s0_0, sp10);
    }
    if (((u8 *)arg0)[0x14D] == 4) {
s32 __repair_branch_temp_s0_1;

        __repair_branch_temp_s0_1 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x14A;
        sp10[1] = 0x32;
        sp10[2] = 0;
        espCall(0x03080900, 0, __repair_branch_temp_s0_1, sp10);
        espCall(0x03080900, 0, __repair_branch_temp_s0_1, sp10);
        espCall(0x02000900, (s16) (gPlayerCdirY + 0x694), __repair_branch_temp_s0_1, sp10);
    }
}
