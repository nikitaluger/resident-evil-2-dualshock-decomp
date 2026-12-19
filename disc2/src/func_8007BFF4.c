/* identical to func_8007C03C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8007C5F0(s16 arg0, s16 arg1);
void func_80083DE4(s16 arg0, u8 arg1, u8 arg2, u8 arg3);
extern u8 *D_800EA208[];

void func_8007BFF4(s16 arg0, s16 arg1) {
    u8 *temp_a3;
    u8 *temp_s0;

    temp_s0 = D_800EA208[arg0] + arg1 * 0xB0;
    temp_a3 = *(u8 **)temp_s0;
    *(u8 **)temp_s0 = temp_a3 + 1;
    func_80083DE4((s16)(arg0 | (arg1 << 8)), *(u8 *)(temp_s0 + 0x26), *(u8 *)((u32) * (u8 *)(temp_s0 + 0x17) + (u32)temp_s0 + 0x37), *temp_a3);
    *(s32 *)(temp_s0 + 0x90) = func_8007C5F0(arg0, arg1);
}
