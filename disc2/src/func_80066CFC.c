/* identical to func_80066D24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];

void func_8001569C(u8 *arg0, s16 arg1, s16 arg2);
s32 func_80015714(void *pEm, s32 Dir, s32 Add_dir);
u32 func_8002959C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005C018(s32 arg0, s32 arg1, u8 *arg2);

s32 func_80066CFC(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;

    if (func_80015714(arg0, *(s16 *)(arg0 + 0x1C4), 0x80) == 0) {
        return 1;
    }
    func_8001569C(arg0, *(s16 *)(arg0 + 0x1C4), *(s16 *)(arg0 + 0x1C6));
    temp_v1 = *(*(s32 **)(arg0 + 0x178));
    if (temp_v1 & 0x4000) {
        func_8005C018(0, (((u32)(temp_v1 & 0x2000) >> 0xD) * 3) + 4, arg0);
        D_800CFBAE[0] |= 2;
    }
    func_8002959C(arg0, arg1, arg2, 0x200);
    return 0;
}
