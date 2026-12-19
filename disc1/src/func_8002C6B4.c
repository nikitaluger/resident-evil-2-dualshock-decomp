void func_8002C7AC(u8);
u32 Hit_ck_point4(s8 *, s8 *);
extern s32 gGame;
extern void *D_800CE33C;
extern u8 D_800CFBF2;

s32 func_8002C6B4(s32 arg0) {
    s32 *held_D_800CC1E8 = &gGame;
    u8 temp_v1;
    u8 var_a0;
    u8 *var_s1;

    var_s1 = (u8 *)D_800CE33C + 0x14;
    if (var_s1[2] == D_800CFBF2) {
        do {
            if (var_s1[0] != 0) {
                temp_v1 = var_s1[1];
                if (temp_v1 == 0xFF || temp_v1 == *(u8 *)((u8 *)held_D_800CC1E8 + 0x3B16)) {
                    if (Hit_ck_point4((s8 *)((u8 *)held_D_800CC1E8 + 0x3A48), (s8 *)var_s1) != 0) {
                        var_a0 = var_s1[3];
                        goto block_11;
                    }
                }
            }
            var_s1 += 0x14;
        } while (var_s1[2] == *(u8 *)((u8 *)held_D_800CC1E8 + 0x3A0A));
    }
    if (arg0 == 0) {
        return 0;
    }
    var_a0 = *(u8 *)((u8 *)held_D_800CC1E8 + 0x3A0A);
block_11:
    func_8002C7AC((s8) var_a0);
    return 1;
}
