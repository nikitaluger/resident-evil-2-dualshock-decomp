s32 espCall(s32, s16, s32, s16 *);    /* extern */
extern u16 Player_Cdir_y;

void func_8004429C(void *arg0) {
    s16 sp10[3];

    if (((u8 *)arg0)[0x14D] == 1) {
        s32 temp_s0;
        temp_s0 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x8A;
        sp10[1] = 0x267;
        sp10[2] = 8;
        espCall(0x030A0E00, 0, temp_s0, sp10);
        espCall(0x01000E00, 0, temp_s0, sp10);
    }
    if (((u8 *)arg0)[0x14D] == 3) {
        s32 temp_s0;
        temp_s0 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0xA0;
        sp10[1] = 0xC8;
        sp10[2] = 0x3C;
        espCall(0x03080900, 0, temp_s0, sp10);
        espCall(0x03080900, 0, temp_s0, sp10);
        espCall(0x02000700, (s16) (Player_Cdir_y + 0x514), temp_s0, sp10);
    }
}
