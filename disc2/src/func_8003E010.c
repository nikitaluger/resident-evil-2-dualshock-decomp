/* identical to func_8003DFF4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
s32 func_80015FE8(void);
u32 func_8002959C(u8 *, u32, u32, u32);
s32 func_8001BF10(s32, s16, void *, s16 *);
s32 func_8005C018(s32, s32, void *);
extern s32 D_800CFB90[];
extern u8 D_80010ED8;

typedef struct {
    s16 v[3];
} S3DFF4Table;

typedef struct {
    u8 pad00[6];
    u8 unk_06;
    u8 pad07[0x6F];
    s16 unk_76;
    u8 pad78[0x94];
    s16 unk_10C;
    u8 pad10E[0x36];
    s32 unk_144;
    s16 unk_148;
    u8 pad14A[2];
    s32 unk_14C;
    u8 pad150;
    s8 unk_151;
    u8 pad152[0x26];
    s32 *unk_178;
    u8 pad17C[4];
    u32 unk_180;
    u32 unk_184;
    u8 pad188[0x10];
    void *unk_198;
} S3DFF4Arg0;

void func_8003E010(S3DFF4Arg0 *arg0) {
    S3DFF4Table tab;
    s16 sp18[3];
    s32 temp_v1_2;
    void *temp_s1;
    void *temp_s1_2;

    tab = *(S3DFF4Table *)&D_80010ED8;
    switch (arg0->unk_06) {
    case 0:
        arg0->unk_14C = tab.v[arg0->unk_151] + 0x70000;
        arg0->unk_06 = 1;
        arg0->unk_144 = 0;
        arg0->unk_148 = 0;
        D_800CFB90[0] &= ~0x80;
        D_800CFB90[0] &= ~0x40;
        /* fallthrough */
    case 1:
        func_8002959C((u8 *)arg0, arg0->unk_180, arg0->unk_184, 0x200);
        temp_v1_2 = *arg0->unk_178;
        if (temp_v1_2 & 0x4000) {
            func_8005C018(0, (((u32)(temp_v1_2 & 0x2000) >> 0xD) * 3) + 4, arg0);
            *D_800CFBAE |= 2;
        }
        if ((arg0->unk_10C != 0) && (((u8 *)&arg0->unk_14C)[1] & 1)) {
            temp_s1 = arg0->unk_198;
            sp18[0] = 0;
            sp18[1] = 0x12C;
            sp18[2] = 0;
            if (arg0->unk_10C < *(s32 *)((u8 *)temp_s1 + 0x7C4) + 0x12C) {
                func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, arg0->unk_76, (void *)((u8 *)temp_s1 + 0x7AC), sp18);
            }
            temp_s1_2 = arg0->unk_198;
            if (arg0->unk_10C < *(s32 *)((u8 *)temp_s1_2 + 0x9C8) + 0x12C) {
                func_8001BF10(((func_80015FE8() * 4) + 0x60C) | 0x1A000000, arg0->unk_76, (void *)((u8 *)temp_s1_2 + 0x9B0), sp18);
            }
        }
        break;
    }
}
