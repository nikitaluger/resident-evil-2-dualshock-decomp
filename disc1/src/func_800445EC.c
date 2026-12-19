s32 espCall(s32, s16, s32, s16 *);
extern u8 gStatusFlags[];
extern u16 Player_Cdir_y;

void func_800445EC(void *arg0) {
    s16 sp10[3];

    if (((u8 *)arg0)[0x14D] == 1) {
        s32 temp_s0;
        temp_s0 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x82;
        sp10[1] = 0x384;
        sp10[2] = -0xA;
        espCall(0x030A1800, 0, temp_s0, sp10);
        espCall(0x01002000, 0, temp_s0, sp10);
        sp10[1] = 0x44C;
        espCall(0x01023000, 0, temp_s0, sp10);
    }
    if (((u8 *)arg0)[0x14D] == 4) {
        s32 temp_s0;
        temp_s0 = *(s32 *)((u8 *)arg0 + 0x198) + 0x7AC;
        sp10[0] = 0x14A;
        sp10[1] = 0x32;
        sp10[2] = 0;
        espCall(0x03080900, 0, temp_s0, sp10);
        espCall(0x03080900, 0, temp_s0, sp10);
        espCall(0x02000900, (s16) (Player_Cdir_y + 0x694), temp_s0, sp10);
    }
    {
        s32 *temp_v0;
        s32 temp_v1;
        temp_v0 = &gStatusFlags;
        temp_v1 = *temp_v0;
        *temp_v0 = temp_v1 & ~0x80;
    }
}
