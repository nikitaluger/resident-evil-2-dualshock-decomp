/* identical to func_80045354 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8001BF10(s32, s16, s32, s16 *);
s32 func_80043D08(void *);
extern u8 D_800CFBB8;
extern u16 D_800CFC26;

void func_8004532C(void *arg0) {
    s16 sp10[3];
    register s32 temp_v1;
    s32 temp_s0;

    if ((*(u8 *)((s8 *)arg0 + 0x14D) % 3) == 1) {
        temp_v1 = *(s32 *)((s8 *)arg0 + 0x198) + 0x764;
        sp10[0] = 0x46;
        sp10[1] = 0x3E8;
        if ((u8) D_800CFBB8 >= 4U) {
            sp10[2] = -0x64;
        } else {
            sp10[2] = -0x3C;
        }
        temp_s0 = temp_v1 + 0x48;
        func_8001BF10(0x01011000, 0, temp_s0, sp10);
        func_8001BF10(0x030C1000, 0, temp_s0, sp10);
        func_80043D08(arg0);
    }
    if ((*(u8 *)((s8 *)arg0 + 0x14D) % 6) == 1) {
        s32 base2 = *(s32 *)((s8 *)arg0 + 0x198);
        sp10[0] = 0xAA;
        sp10[1] = 0x118;
        sp10[2] = 0x50;
        func_8001BF10(0x02010900, (s16)(D_800CFC26 + 0x4B0), base2 + 0x7AC, sp10);
    }
}
