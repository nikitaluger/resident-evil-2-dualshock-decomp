/* identical to func_800620EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct S8001196C {
    s8 a;
    s8 b;
    s8 c;
};
extern struct S8001196C D_8001196C;
void func_800152C8(u8 *arg0, s32 arg1);
void func_80015E7C(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void func_8002959C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005C018(s32 arg0, s32 arg1, u8 *arg2);

void func_800620C4(u8 *arg0) {
    struct S8001196C sp10;
    s32 temp_v1_2;
    u8 temp_v1;

    sp10 = D_8001196C;
    temp_v1 = arg0[6];
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            goto block_4;
        }
        goto block_6;
    }
    temp_v1_2 = ((u8 *)(&sp10))[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    temp_v1_2 += 0x70000;
    *(s32 *)(arg0 + 0x14C) = temp_v1_2;
block_4:
    func_80015E7C(arg0, *(u8 **)(arg0 + 0x180), *(u8 **)(arg0 + 0x184), 0);
    func_8002959C(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
    temp_v1_2 = *(*(s32 **)(arg0 + 0x178));
    if (temp_v1_2 & 0x4000) {
        func_8005C018(1, (((u32)(temp_v1_2 & 0x2000)) >> 0xD) * 3 + 4, arg0);
    }
block_6:
    if (arg0[0x14E] != 0) {
        *(u16 *)(arg0 + 0x144) = (s16)(*(u16 *)(arg0 + 0x144)) >> 1;
    }
    if (*(s16 *)(arg0 + 0x10C) < (*(s16 *)(arg0 + 0x1C2) - 0x1F4)) {
        *(u16 *)(arg0 + 0x144) = *(u16 *)(arg0 + 0x144) - ((s16)(*(u16 *)(arg0 + 0x144)) / 3);
    }
    func_800152C8(arg0, 0);
}
