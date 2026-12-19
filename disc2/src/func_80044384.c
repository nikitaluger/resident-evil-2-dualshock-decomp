/* identical to func_800443AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8001BF10(s32 arg0, s16 arg1, s32 arg2, s16 *arg3);
extern u16 D_800CFC26;

void func_80044384(u8 *arg0) {
    s16 sp10[3];
    s32 temp_s0;
    u8 temp_v1;

    temp_v1 = arg0[0x14D];
    if ((temp_v1 == 1) || (temp_v1 == 4) || (temp_v1 == 7)) {
        s32 temp_s0_1;

        temp_s0_1 = *(s32 *)(arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x78;
        sp10[1] = 0x258;
        sp10[2] = -0x8A;
        func_8001BF10(0x030A0D00, 0, temp_s0_1, sp10);
        func_8001BF10(0x01000D00, 0, temp_s0_1, sp10);
    }
    if ((arg0[0x14D] == 3) || (arg0[0x14D] == 6) || (arg0[0x14D] == 0xA)) {
        s32 temp_s0_2;

        temp_s0_2 = *(s32 *)(arg0 + 0x198) + 0x7AC;
        sp10[0] = 0xA0;
        sp10[1] = 0xC8;
        sp10[2] = 0x3C;
        func_8001BF10(0x03080900, 0, temp_s0_2, sp10);
        func_8001BF10(0x03080900, 0, temp_s0_2, sp10);
        func_8001BF10(0x02000700, (s16)(D_800CFC26 + 0x514), temp_s0_2, sp10);
    }
}
