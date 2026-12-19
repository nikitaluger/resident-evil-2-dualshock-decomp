/* identical to func_80044730 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8001BF10(s32, s16, s32, s16 *);
s32 func_8005BA00(s32, void *);
extern u16 D_800CFC26;

void func_80044708(void *arg0) {
    s16 sp10[3];
    s32 temp_s0;
    s32 temp_v1;

    if (((u8 *)arg0)[0x14D] == 1) {
s32 __repair_branch_temp_s0_0;

        __repair_branch_temp_s0_0 = *(s32 *)((u8 *)arg0 + 0x198);
        __repair_branch_temp_s0_0 += 0x7AC;
        sp10[0] = 0x96;
        sp10[1] = 0x514;
        sp10[2] = 0;
        func_8001BF10(0x01001D00, 0, __repair_branch_temp_s0_0, sp10);
        func_8001BF10(0x01041000, 0, __repair_branch_temp_s0_0, sp10);
        func_8001BF10(0x030C1800, 0, __repair_branch_temp_s0_0, sp10);
        sp10[1] = 0x708;
        func_8001BF10(0x030E1000, 0, __repair_branch_temp_s0_0, sp10);
        func_8001BF10(0x01025000, 0, __repair_branch_temp_s0_0, sp10);
        sp10[1] = 0x8FC;
        func_8001BF10(0x030E1D00, 0, __repair_branch_temp_s0_0, sp10);
    }
    if (((u8 *)arg0)[0x14D] == 0x1A) {
s32 __repair_branch_temp_s0_1;

        __repair_branch_temp_s0_1 = *(s32 *)((u8 *)arg0 + 0x198);
        __repair_branch_temp_s0_1 += 0x7AC;
        sp10[0] = 0xB8;
        sp10[1] = 0x22E;
        sp10[2] = -0x50;
        func_8001BF10(0x03080D00, 0, __repair_branch_temp_s0_1, sp10);
        func_8001BF10(0x02020900, (s16)(D_800CFC26 + 0x514), __repair_branch_temp_s0_1, sp10);
    }
    if (((u8 *)arg0)[0x14D] == 0x1B) {
s32 __repair_branch_temp_s0_2;

        __repair_branch_temp_s0_2 = *(s32 *)((u8 *)arg0 + 0x198);
        sp10[0] = 0xB8;
        sp10[1] = 0x21A;
        sp10[2] = -0x50;
        func_8001BF10(0x03080D00, 0, __repair_branch_temp_s0_2 + 0x7AC, sp10);
    }
    temp_v1 = *(*(s32 **)((u8 *)arg0 + 0x178));
    if (temp_v1 & 0x100000) {
        func_8005BA00((temp_v1 & 0xF0000) | 0x01000001, (u8 *)arg0 + 0x38);
    }
}
