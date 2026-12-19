/* identical to func_8003CBDC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
struct SWalkMot {
    s16 a;
    s16 b;
    s16 c;
};
extern struct SWalkMot D_80010ED8;
extern s32 D_800CFB90[];
void func_800152C8(u8 *arg0, s32 arg1);
void func_80015E7C(u8 *arg0, u8 *arg1, u8 *arg2, u32 arg3);
void func_8002959C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005C018(s32 arg0, s32 arg1, u8 *arg2);
s32 func_80015FE8(void);
void func_8001BF10(s32 arg0, s16 arg1, void *arg2, s16 *arg3);

void func_8003CBF8(u8 *arg0) {
    struct SWalkMot sp10;
    s16 sp18[3];
    s32 temp_v1_2;
    s32 temp_v1_2_own;
    s32 g_tmp;
    u8 temp_v1;
    u8 *temp_s1;
    u8 *temp_s1_2;

    sp10 = D_80010ED8;
    temp_v1 = arg0[6];
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            goto block_4;
        }
        goto block_end;
    }
    temp_v1_2_own = ((s16 *)(&sp10))[*(s8 *)(arg0 + 0x151)];
    arg0[6] = 1;
    *(s32 *)(arg0 + 0x14C) = temp_v1_2_own + 0x70000;
    g_tmp = D_800CFB90[0] & ~0x80;
    g_tmp &= ~0x40;
    D_800CFB90[0] = g_tmp;
    {
        extern u16 D_800CFBF4[];
        u16 f_tmp;
        f_tmp = D_800CFBAE[0];
        D_800CFBF4[1] = f_tmp | 2;
    }
block_4:
    func_80015E7C(arg0, *(u8 **)(arg0 + 0x180), *(u8 **)(arg0 + 0x184), 0);
    func_8002959C(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
    temp_v1_2 = *(*(s32 **)(arg0 + 0x178));
    if (temp_v1_2 & 0x4000) {
        func_8005C018(0, (((u32)(temp_v1_2 & 0x2000)) >> 0xD) * 3 + 4, arg0);
        D_800CFBAE[0] |= 2;
    }
    if ((*(s16 *)(arg0 + 0x10C) != 0) && (*(u8 *)(arg0 + 0x14D) & 1)) {
        temp_s1 = *(u8 **)(arg0 + 0x198);
        sp18[0] = 0;
        sp18[1] = 0x12C;
        sp18[2] = 0;
        if (*(s16 *)(arg0 + 0x10C) < (*(s32 *)(temp_s1 + 0x7C4) + 0x12C)) {
            func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, *(s16 *)(arg0 + 0x76), temp_s1 + 0x7AC, sp18);
        }
        temp_s1_2 = *(u8 **)(arg0 + 0x198);
        if (*(s16 *)(arg0 + 0x10C) < (*(s32 *)(temp_s1_2 + 0x9C8) + 0x12C)) {
            func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, *(s16 *)(arg0 + 0x76), temp_s1_2 + 0x9B0, sp18);
        }
    }
block_end:
    if (*(s16 *)(arg0 + 0x10C) < (*(s16 *)(arg0 + 0x1C2) - 0x1F4)) {
        *(u16 *)(arg0 + 0x144) = *(u16 *)(arg0 + 0x144) - ((s16)(*(u16 *)(arg0 + 0x144)) / 3);
    }
    func_800152C8(arg0, 0);
}
