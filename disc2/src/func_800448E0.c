/* identical to func_80044908 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8001BF10(s32, s16, s32, s16 *);
extern s32 D_800CFB90[];
extern u16 D_800CFC26;

void func_800448E0(void *arg0) {
    s16 sp10[3];
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;

    if (((u8 *)arg0)[0x14D] == 1) {
        temp_s0 = *(s32 *)((u8 *)arg0 + 0x198);
        sp10[0] = 0x30C;
        sp10[1] = 0x532;
        sp10[2] = 0;
        temp_s0 += 0x7AC;
        func_8001BF10(0x01002900, 0, temp_s0, sp10);
        func_8001BF10(0x01041600, 0, temp_s0, sp10);
        func_8001BF10(0x01054000, 0, temp_s0, sp10);
        func_8001BF10(0x030C1600, 0, temp_s0, sp10);
        sp10[0] = 0x3BF;
        sp10[1] = 0x65E;
        func_8001BF10(0x030E0E00, 0, temp_s0, sp10);
        func_8001BF10(0x01041800, 0, temp_s0, sp10);
        sp10[0] = 0x4E5;
        sp10[1] = 0x852;
        func_8001BF10(0x030E1600, 0, temp_s0, sp10);
        func_8001BF10(0x01035900, 0, temp_s0, sp10);
        func_8001BF10(0x01041A00, 0, temp_s0, sp10);
        sp10[0] = 0x646;
        sp10[1] = 0xAAA;
        func_8001BF10(0x030E2000, 0, temp_s0, sp10);
    }
    if (((u8 *)arg0)[0x14D] == 5) {
        temp_s0_2 = *(s32 *)((u8 *)arg0 + 0x198);
        sp10[0] = 0xB8;
        sp10[1] = 0x22E;
        sp10[2] = -0x50;
        temp_s0_2 += 0x7AC;
        func_8001BF10(0x03080D00, 0, temp_s0_2, sp10);
        func_8001BF10(0x02020900, (s16)(D_800CFC26 + 0x514), temp_s0_2, sp10);
    }
    if (((u8 *)arg0)[0x14D] == 6) {
        temp_s0_3 = *(s32 *)((u8 *)arg0 + 0x198);
        sp10[0] = 0xB8;
        sp10[1] = 0x21A;
        sp10[2] = -0x50;
        func_8001BF10(0x03080D00, 0, temp_s0_3 + 0x7AC, sp10);
    }
    D_800CFB90[0] &= ~0x80;
}
