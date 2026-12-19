/* identical to func_800624F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SV3 {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SV3 D_80011964;
void func_8002959C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005C018(s32 arg0, s32 arg1, u8 *arg2);

void func_800624D0(u8 *arg0) {
    struct SV3 sp10;
    s32 temp_v1_2;
    s32 __repair_temp_v1_2_1;
    u8 temp_v1;

    sp10 = D_80011964;
    temp_v1 = arg0[6];
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            goto block_4;
        }
        return;
    }
    temp_v1_2 = ((s16 *)&sp10)[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    *(s32 *)(arg0 + 0x144) = 0;
    *(s16 *)(arg0 + 0x148) = 0;
    *(s32 *)(arg0 + 0x14C) = temp_v1_2 + 0x70000;
block_4:
    func_8002959C(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
    __repair_temp_v1_2_1 = *(*(s32 **)(arg0 + 0x178));
    if (__repair_temp_v1_2_1 & 0x4000) {
        func_8005C018(0, (((u32)(__repair_temp_v1_2_1 & 0x2000) >> 0xD) * 3) + 4, arg0);
    }
}
