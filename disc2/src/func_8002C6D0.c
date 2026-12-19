/* identical to func_8002C6B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8002C7C8(u8);
u32 func_8002C83C(s8 *, s8 *);
extern s32 D_800CC1A0;
extern void *D_800CE2F4;
extern u8 D_800CFBAA;

s32 func_8002C6D0(s32 arg0) {
    s32 *held_D_800CC1E8 = &D_800CC1A0;
    u8 temp_v1;
    u8 var_a0;
    u8 *var_s1;

    var_s1 = (u8 *)D_800CE2F4 + 0x14;
    if (var_s1[2] == D_800CFBAA) {
        do {
            if (var_s1[0] != 0) {
                temp_v1 = var_s1[1];
                if (temp_v1 == 0xFF || temp_v1 == *(u8 *)((u8 *)held_D_800CC1E8 + 0x3B16)) {
                    if (func_8002C83C((s8 *)((u8 *)held_D_800CC1E8 + 0x3A48), (s8 *)var_s1) != 0) {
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
    func_8002C7C8((s8) var_a0);
    return 1;
}
