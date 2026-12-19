/* identical to func_800444E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8001BF10(s32, s16, s32, s16 *);    /* extern */
extern u16 D_800CFC26;

void func_800444B8(void *arg0) {
    s16 sp10[3];
    s32 temp_s0;

    if (((u8 *)arg0)[0x14D] == 1) {
s32 __repair_branch_temp_s0_0;

        __repair_branch_temp_s0_0 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x6E;
        sp10[1] = 0x29E;
        sp10[2] = -0xA;
        func_8001BF10(0x030A1400, 0, __repair_branch_temp_s0_0, sp10);
        func_8001BF10(0x01001D00, 0, __repair_branch_temp_s0_0, sp10);
    }
    if (((u8 *)arg0)[0x14D] == 4) {
s32 __repair_branch_temp_s0_1;

        __repair_branch_temp_s0_1 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x14A;
        sp10[1] = 0x32;
        sp10[2] = 0;
        func_8001BF10(0x03080900, 0, __repair_branch_temp_s0_1, sp10);
        func_8001BF10(0x03080900, 0, __repair_branch_temp_s0_1, sp10);
        func_8001BF10(0x02000900, (s16) (D_800CFC26 + 0x694), __repair_branch_temp_s0_1, sp10);
    }
}
