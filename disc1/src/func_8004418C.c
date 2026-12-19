extern u16 Player_Cdir_y;
s32 espCall(s32 arg0, s16 arg1, s32 arg2, s16 *arg3);

void func_8004418C(u8 *arg0) {
    s16 sp10[3];
    s32 temp_s0;

    if (arg0[0x14D] == 1) {
s32 __repair_branch_temp_s0_0;

        __repair_branch_temp_s0_0 = *(s32 *)(arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x8A;
        sp10[1] = 0x267;
        sp10[2] = 8;
        espCall(0x030A0E00, 0, __repair_branch_temp_s0_0, sp10);
        espCall(0x01000E00, 0, __repair_branch_temp_s0_0, sp10);
    }
    if (arg0[0x14D] == 3) {
s32 __repair_branch_temp_s0_1;

        __repair_branch_temp_s0_1 = *(s32 *)(arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x15E;
        sp10[1] = 0x28;
        sp10[2] = -0xF;
        espCall(0x03080900, 0, __repair_branch_temp_s0_1, sp10);
        espCall(0x03080900, 0, __repair_branch_temp_s0_1, sp10);
        espCall(0x02000700, (s16)(Player_Cdir_y + 0x514), __repair_branch_temp_s0_1, sp10);
    }
}
