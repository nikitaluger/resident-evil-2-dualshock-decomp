/* identical to pl_mv0a in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
s32 func_8005C018(s32 arg0, s32 arg1, void *arg2);
void func_8005BA00(s32 arg0, void *arg1);
u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void func_800152C8(void *arg0, s32 arg1);
void func_80016200(u8 *arg0, u32 arg1, u32 arg2);
void func_80039530(s32 arg0, s32 arg1, s32 arg2);
void func_800395D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern u8 D_80010ED8;

typedef struct {
    s16 v[3];
} S3F174Table;

typedef struct {
    u8 pad00[4];
    s32 unk_04;
    u8 unk_08;
    u8 pad09[0x6D];
    u16 unk_76;
    u8 pad78[0xCC];
    s16 unk_144;
    u8 pad146[2];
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
} S3F174Arg0;

void func_8003F190(S3F174Arg0 *arg0, u32 arg1, u32 arg2) {
    S3F174Table tab;
    s32 temp_v1;

    tab = *(S3F174Table *)&D_80010ED8;
    switch (((u8 *)arg0)[6]) {
    case 0:
        ((u8 *)arg0)[6] = 1;
        arg0->unk_14C = tab.v[arg0->unk_151] + 0x70000;
        /* fallthrough */
    case 1:
        temp_v1 = *arg0->unk_178;
        if (temp_v1 & 0x4000) {
            func_8005C018(1, (((u32)(temp_v1 & 0x2000) >> 0xD) * 3) + 4, arg0);
            *D_800CFBAE |= 4;
        }
        func_8002959C((u8 *)arg0, arg0->unk_180, arg0->unk_184, 0x200);
        if (arg0->unk_76 & 0x200) {
            arg0->unk_76 += (arg0->unk_76 >> 2) & 0xFF;
        } else {
            arg0->unk_76 -= (arg0->unk_76 >> 2) & 0xFF;
        }
        if ((arg0->unk_76 & 0x3E0) == 0) {
            arg0->unk_76 &= 0xFF00;
            ((u8 *)arg0)[6] = 2;
        }
        break;
    case 2:
        ((u8 *)arg0)[6] = 3;
        arg0->unk_14C = 0x70007;
        /* fallthrough */
    case 3:
        ((u8 *)arg0)[6] += func_8002959C((u8 *)arg0, arg1, arg2, 0x200);
        break;
    case 4:
        ((u8 *)arg0)[6] = 5;
        arg0->unk_14C = 0x70008;
        /* fallthrough */
    case 5:
        if (((u8 *)arg0)[0x14D] == 1) {
            func_8005BA00(0x2040001, (u8 *)arg0 + 0x38);
            func_80039498(2, 0);
            func_80039530(3, 0x96, 0);
            func_800395D4(0x14, 0x96, 0, 3);
        }
        func_8002959C((u8 *)arg0, arg1, arg2, 0x200);
        if (arg0->unk_08 == 15) {
            arg0->unk_144 = 5;
        }
        if (*arg0->unk_178 & 0x2000) {
            if (arg0->unk_08 != 15) {
                func_80016200((u8 *)arg0, 1, 0);
            } else {
                func_80016200((u8 *)arg0, 1, 1);
            }
        }
        arg0->unk_148 = 0;
        func_800152C8(arg0, 0);
        break;
    case 6:
        ((u8 *)arg0)[6] += func_8002959C((u8 *)arg0, arg1, arg2, 0x10200);
        break;
    case 7:
        arg0->unk_04 = 1;
        break;
    }
}
