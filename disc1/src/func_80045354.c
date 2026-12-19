s32 espCall(s32, s16, s32, s16 *);
s32 Pl_weapon_vib(void *);
extern u8 D_800CFC00;
extern u16 Player_Cdir_y;

void func_80045354(void *arg0) {
    s16 sp10[3];
    register s32 temp_v1;
    s32 temp_s0;

    if ((*(u8 *)((s8 *)arg0 + 0x14D) % 3) == 1) {
        temp_v1 = *(s32 *)((s8 *)arg0 + 0x198) + 0x764;
        sp10[0] = 0x46;
        sp10[1] = 0x3E8;
        if ((u8) D_800CFC00 >= 4U) {
            sp10[2] = -0x64;
        } else {
            sp10[2] = -0x3C;
        }
        temp_s0 = temp_v1 + 0x48;
        espCall(0x01011000, 0, temp_s0, sp10);
        espCall(0x030C1000, 0, temp_s0, sp10);
        Pl_weapon_vib(arg0);
    }
    if ((*(u8 *)((s8 *)arg0 + 0x14D) % 6) == 1) {
        s32 base2 = *(s32 *)((s8 *)arg0 + 0x198);
        sp10[0] = 0xAA;
        sp10[1] = 0x118;
        sp10[2] = 0x50;
        espCall(0x02010900, (s16)(Player_Cdir_y + 0x4B0), base2 + 0x7AC, sp10);
    }
}
