/* identical to func_80062318 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct S80011970 {
    s8 a;
    s8 b;
    s8 c;
};
extern struct S80011970 D_80011970;
extern u8 D_800CFBB0[];
void func_800152C8(u8 *arg0, s32 arg1);
s32 func_80015614(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
void func_80015E7C(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void func_8002959C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005C018(s32 arg0, s32 arg1, u8 *arg2);

void func_800622F0(u8 *arg0, u8 *arg1, u8 *arg2) {
    struct S80011970 sp10;
    s32 temp_v0;
    s32 temp_v1_2;
s32 __repair_phase_temp_v1_2;
    u8 temp_v1;

    sp10 = D_80011970;
    temp_v1 = arg0[6];
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            goto block_6;
        }
        goto block_end;
    }
    temp_v1_2 = ((u8 *)(&sp10))[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    *(u8 *)(arg0 + 0x16A) = 0;
    *(s32 *)(arg0 + 0x14C) = temp_v1_2 + 0x70000;
    temp_v0 = func_80015614(&D_800CFBB0[0], *(s32 *)(arg0 + 0x38), *(s32 *)(arg0 + 0x40), 1);
    *(s16 *)(arg0 + 0x15A) = (s16)(temp_v0 << 7);
    if ((temp_v0 << 0x17) == 0) {
        *(s16 *)(arg0 + 0x15A) = 0x80;
    }
    *(s16 *)(arg0 + 0x158) = 0x3C;
block_6:
    func_80015E7C(arg0, arg1, arg2, 0);
    func_8002959C(arg0, (s32)arg1, (s32)arg2, 0x200);
    __repair_phase_temp_v1_2 = *(*(s32 **)(arg0 + 0x178));
    if (__repair_phase_temp_v1_2 & 0x4000) {
        func_8005C018(0, (((u32)(__repair_phase_temp_v1_2 & 0x2000)) >> 0xD) * 3 + 4, arg0);
    }
    *(u8 *)(arg0 + 0x16A) = *(u8 *)(arg0 + 0x16A) + 1;
block_end:
    if (arg0[0x14E] != 0) {
        *(u16 *)(arg0 + 0x144) = (s16)(*(u16 *)(arg0 + 0x144)) >> 1;
    }
    func_800152C8(arg0, 0);
}
