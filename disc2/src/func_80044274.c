/* identical to func_8004429C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8001BF10(s32, s16, s32, s16 *);    /* extern */
extern u16 D_800CFC26;

void func_80044274(void *arg0) {
    s16 sp10[3];

    if (((u8 *)arg0)[0x14D] == 1) {
        s32 temp_s0;
        temp_s0 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x8A;
        sp10[1] = 0x267;
        sp10[2] = 8;
        func_8001BF10(0x030A0E00, 0, temp_s0, sp10);
        func_8001BF10(0x01000E00, 0, temp_s0, sp10);
    }
    if (((u8 *)arg0)[0x14D] == 3) {
        s32 temp_s0;
        temp_s0 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0xA0;
        sp10[1] = 0xC8;
        sp10[2] = 0x3C;
        func_8001BF10(0x03080900, 0, temp_s0, sp10);
        func_8001BF10(0x03080900, 0, temp_s0, sp10);
        func_8001BF10(0x02000700, (s16) (D_800CFC26 + 0x514), temp_s0, sp10);
    }
}
