/* identical to func_801C0F98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CE598[];
extern void D_801C3A98(void);
void func_8008F8D0(u8 *arg0, u8 *arg1);

typedef struct SrcEntry {
    u16 unk_0;
    u16 unk_2;
    u8 unk_4;
    u8 unk_5;
} SrcEntry;

extern SrcEntry D_801C3A88[];

typedef struct DstEntry {
    u8 pad0[4];
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 pad7[5];
    u8 unk_C;
    u8 unk_D;
    u8 padE[2];
    u16 unk_10;
    u16 unk_12;
} DstEntry;

void func_801C0F98(s8 *arg0) {
    s32 var_s1;
    s32 var_s0;
    u8 *pD;
    u8 *temp_s5;
    u8 *temp_a0;
    DstEntry *dst;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s6;
    u8 v;
    s32 c80;

    var_s1 = 0xC;
    c80 = 0x80;
    pD = D_800CE598;
    temp_s5 = D_800CE598 - 0x23B0;
    temp_s6 = (u8 *)((u8 *)&D_801C3A98 + 0x78) + arg0[0x784] * 6;
    for (; (u32)(var_s1 & 0xFF) < 0x12U; var_s1++) {
        var_s0 = var_s1 & 0xFF;
        temp_a0 = (u8 *)(var_s0 + (s32)temp_s6);
        if (temp_a0[-0xC] != 0xFF) {
            temp_s0 = (u8 *)(arg0 + ((var_s0 << 6) + 4));
            v = *pD;
            dst = (DstEntry *)(temp_s0 + v * 0x14);
            dst->unk_6 = c80;
            dst->unk_5 = c80;
            dst->unk_4 = c80;
            dst->unk_10 = D_801C3A88[temp_a0[-0xC]].unk_0;
            dst->unk_12 = D_801C3A88[temp_a0[-0xC]].unk_2;
            dst->unk_C = D_801C3A88[temp_a0[-0xC]].unk_4;
            dst->unk_D = D_801C3A88[temp_a0[-0xC]].unk_5;
            temp_s0_2 = temp_s0 + (v * 0xC + 0x28);
            func_8008F8D0((u8 *)((*pD << 0xC) + (s32)temp_s5), (u8 *)dst);
            func_8008F8D0((u8 *)((*pD << 0xC) + (s32)temp_s5), temp_s0_2);
        }
    }
}
