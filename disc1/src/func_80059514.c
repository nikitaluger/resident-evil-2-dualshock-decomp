void SsSeqClose(s16);
void SsSeqStop(s16);
s32 SsIsEos(s8, s32);
s32 func_8007F358(s32);
void SsVabClose(s8);
extern s8 Reverb_flg;
extern u8 Vab_id[];
extern u8 D_800D75C0[];
extern s8 D_800D75C2;
extern s32 D_800D75DA;
extern s32 D_800EADE4;
extern s32 RoomVbSize;

void func_80059514(void) {
    s32 var_s1;
    s8 *var_s0;
    s8 *var_s0_2;
    s8 temp_a0;
    s8 temp_a0_2;
    s32 minus_one;

    var_s0 = &D_800D75C2;
    var_s1 = 0;
    RoomVbSize = 0;
    D_800EADE4 = 0;
    Reverb_flg = 0;
    do {
        if (D_800D75C0[var_s1] != 0) {
            if ((SsIsEos(*var_s0, 0) << 0x10) != 0) {
                SsSeqStop((s16) *var_s0);
            }
            D_800D75C0[var_s1] = 0;
        }
        temp_a0 = *var_s0;
        if (temp_a0 >= 0) {
            SsSeqClose((s16) temp_a0);
            (&D_800D75C2)[var_s1] = -1;
        }
        var_s0 += 8;
        var_s1 += 8;
    } while ((u32) var_s0 < (u32) &D_800D75DA);
    func_8007F358(0);
    minus_one = -1;
    var_s0_2 = Vab_id;
    do {
        temp_a0_2 = *var_s0_2;
        if (temp_a0_2 != minus_one) {
            SsVabClose(temp_a0_2);
            *var_s0_2 = minus_one;
        }
        var_s0_2 += 1;
    } while ((u32) var_s0_2 < (u32) (Vab_id + 7));
}
