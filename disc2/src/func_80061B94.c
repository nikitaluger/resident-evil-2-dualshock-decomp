/* identical to func_80061BBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct S80011964 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct S80011964 D_80011964;
void func_800152C8(u8 *arg0, s32 arg1);
void func_80015E7C(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void func_8002959C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005C018(s32 arg0, s32 arg1, u8 *arg2);

void func_80061B94(u8 *arg0) {
    struct S80011964 sp10;
    s32 temp_v1_2;
s32 __repair_phase_temp_v1_2;
    u8 temp_v1;
    u16 temp_v0;

    sp10 = D_80011964;
    temp_v1 = arg0[6];
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            goto block_4;
        }
        goto block_end;
    }
    temp_v1_2 = ((s16 *)(&sp10))[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    *(u16 *)(arg0 + 0x158) = 0x3C;
    *(u16 *)(arg0 + 0x15A) = 0x3C;
    *(s32 *)(arg0 + 0x14C) = temp_v1_2 + 0x70000;
block_4:
    func_80015E7C(arg0, *(u8 **)(arg0 + 0x180), *(u8 **)(arg0 + 0x184), 0);
    func_8002959C(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
    __repair_phase_temp_v1_2 = *(*(s32 **)(arg0 + 0x178));
    if (__repair_phase_temp_v1_2 & 0x4000) {
        func_8005C018(0, (((u32)(__repair_phase_temp_v1_2 & 0x2000)) >> 0xD) * 3 + 4, arg0);
    }
    if ((*(u16 *)(arg0 + 0x21E) < 0x5DCU) && (*(s32 *)(arg0 + 0x110) & 1)) {
        temp_v0 = *(u16 *)(arg0 + 0x158) - 1;
        *(u16 *)(arg0 + 0x158) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            *(s32 *)(arg0 + 4) = 0x401;
        }
    } else {
        *(u16 *)(arg0 + 0x158) = 0x3C;
    }
    if (*(u32 *)(arg0 + 0x1F0) < 0x5DCU) {
        temp_v0 = *(u16 *)(arg0 + 0x15A) - 1;
        *(u16 *)(arg0 + 0x15A) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            *(s32 *)(arg0 + 4) = 0x401;
        }
    } else {
        *(u16 *)(arg0 + 0x15A) = 0x3C;
    }
block_end:
    if (*(s16 *)(arg0 + 0x10C) < (*(s16 *)(arg0 + 0x1C2) - 0x1F4)) {
        *(u16 *)(arg0 + 0x144) = *(u16 *)(arg0 + 0x144) - ((s16)(*(u16 *)(arg0 + 0x144)) / 3);
    }
    func_800152C8(arg0, 0);
}
