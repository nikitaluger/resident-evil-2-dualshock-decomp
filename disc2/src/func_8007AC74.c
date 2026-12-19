/* identical to func_8007ACBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800EA208[];
s32 func_8007C5F0(s16 arg0, s16 arg1);
void func_800847E4(s16 arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4);

void func_8007AC74(s16 arg0, s16 arg1, u8 arg2) {
    u8 *temp_s1;
    s32 temp_s2;
    u8 *temp_v0;

    temp_s1 = D_800EA208[arg0] + arg1 * 0xB0;
    temp_s2 = *(u8 *)(temp_s1 + 0x17);
    temp_v0 = temp_s1 + temp_s2;
    func_800847E4((s16)(arg0 | (arg1 << 8)), *(u8 *)(temp_s1 + 0x26), *(u8 *)(temp_v0 + 0x37), arg2, *(u8 *)(temp_v0 + 0x27));
    *(s16 *)(temp_s1 + temp_s2 * 2 + 0x60) = arg2;
    *(s32 *)(temp_s1 + 0x90) = func_8007C5F0(arg0, arg1);
}
