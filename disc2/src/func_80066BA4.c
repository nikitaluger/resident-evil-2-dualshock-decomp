/* identical to func_80066BCC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
extern u16 D_800CFBAE[];
s32 func_8008D2AC(s32 arg0);
void func_800152C8(void *arg0, s32 arg1);
void func_80015558(u8 *pEm, s32 Vec_x, s32 Vec_z, s32 Add_dir);
void func_8005C018(s32 arg0, s32 arg1, u8 *arg2);
void func_8002959C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_80066BA4(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;

    func_80015558(arg0, *(s16 *)(arg0 + 0x1C4), *(s16 *)(arg0 + 0x1C6), (1 - (((u16)*(u16 *)(arg0 + 0x144) >> 0xF) * 2)) * *(s16 *)(arg0 + 0x1D4));
    func_800152C8(arg0, 0);
    temp_a1 = *(*(s32 **)(arg0 + 0x178));
    if (temp_a1 & 0x4000) {
        if (arg0[5] == 5) {
            func_8005C018(1, (((u32)(temp_a1 & 0x2000) >> 0xD) * 3) + 4, arg0);
            D_800CFBAE[0] |= 4;
        } else {
            func_8005C018(0, (((u32)(temp_a1 & 0x2000) >> 0xD) * 3) + 4, arg0);
            D_800CFBAE[0] |= 2;
        }
    }
    func_8002959C(arg0, arg1, arg2, 0x200);
    temp_v0 = *(s32 *)(arg0 + 0x38) - *(s16 *)(arg0 + 0x1C4);
    temp_v0_2 = *(s32 *)(arg0 + 0x40) - *(s16 *)(arg0 + 0x1C6);
    return func_8008D2AC((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) < 0x64;
}
