/* identical to func_8006ECB8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 func_80077318(s32 arg0, u32 arg1);
void func_8005BA00(s32 arg0, s32 arg1);
u32 func_80012FB8(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void func_8009061C(s16 *arg0, s32 arg1);
void func_80090358(s32 arg0);
void func_8006DE58(void);
extern u8 D_800D5BA8;
extern u8 D_800D5BAA;
extern u8 D_800D5BC2;
extern u8 D_800D5BD0;
extern u8 D_800D5BD1;
extern u8 D_800CC1A0[];
extern s32 D_800CFB2C;
extern s32 D_800CE2C8;
extern u8 D_800A9AA8[];
extern u8 D_800A9AC0[];
extern u8 D_800AA9FA[];
extern u8 D_800A93D0[];
extern u8 D_800A93D4[];
extern u8 D_800A93D6[];
extern u8 D_800A93D7[];
extern u8 D_800D48C0;
extern u16 D_80098DB8;
extern u8 D_80098DBA;
extern s32 D_800D52C0;
extern s32 D_800D52CC;
extern s16 D_800D52D4;
extern u8 D_800D52D6;
extern u8 D_80011C88[];

void func_8006EC70(void) {
    u8 *pBF0;
    u8 *pCC;
    s32 *pCF;
    u8 temp_s2;
    u8 temp_a1;
    s32 temp_v1;
    s32 temp_a2;
    struct {
        s16 f0;
        s16 f2;
        s16 f4;
        s16 f6;
    } sp;

    pBF0 = &D_800D5BA8;
    pCC = D_800CC1A0;
    switch (D_800D5BAA) {
    case 0:
        temp_s2 = D_800D5BC2;
        if (D_800D5BD1 != 0) {
            if (D_800D5BD0 < 0xA) {
                D_800D5BD1 = 0;
            }
            D_800D5BD0 -= 2;
        } else {
            if (D_800D5BD0 >= 0x51) {
                D_800D5BD1 = 1;
            }
            D_800D5BD0 += 2;
        }
        pCF = &D_800CFB2C;
        if ((*pCF < 0) && (*(pBF0 + 0x1A) >= 2)) {
            if (*(u16 *)(pCC + 0x211C) & 0x1000) {
                temp_a1 = *(D_800A9AA8 + *(pBF0 + 0x1A));
                if ((temp_a1 >= 2) && (func_80077318((s32)((u8 *)pCF + 0x4D94), (u32)temp_a1) != 0)) {
                    *(pBF0 + 0x1A) = *(D_800A9AA8 + *(pBF0 + 0x1A));
                }
            }
            if (*(u16 *)(pCC + 0x211C) & 0x4000) {
                temp_a1 = *(D_800A9AC0 + *(pBF0 + 0x1A));
                if ((temp_a1 >= 2) && (func_80077318((s32)&D_800D48C0, (u32)temp_a1) != 0)) {
                    *(pBF0 + 0x1A) = *(D_800A9AC0 + *(pBF0 + 0x1A));
                }
            }
            if (temp_s2 != *(pBF0 + 0x1A)) {
                *(pBF0 + 2) = 1;
                func_8005BA00(0x04040000, 0);
                return;
            }
        }
        if ((D_800CE2C8 & 0x4000) || (*(s32 *)(pCC + 0x2128) & 0x6000)) {
            func_8005BA00(0x04050000, 0);
            *(pBF0 + 1) = 0;
        }
        break;
    case 1:
        temp_a2 = *(u16 *)(D_800AA9FA + (D_800D5BC2 << 3)) * 8;
        temp_v1 = (D_80098DBA << 0x10) + D_80098DB8;
        D_800D52D4 = 0xAB;
        D_800D52CC = temp_v1;
        D_800D52C0 = *(s32 *)(D_800A93D0 + temp_a2);
        D_800D52D6 = *(D_800A93D7 + temp_a2);
        D_800D52CC = temp_v1 + ((*(D_800A93D6 + temp_a2) << 0x10) + *(u16 *)(D_800A93D4 + temp_a2));
        func_80012FB8(0xAB, (u32 *)0x801A0000, 2, D_80011C88);
        sp.f0 = 0x1C0;
        sp.f2 = 0x100;
        sp.f4 = 0x40;
        sp.f6 = 0x100;
        func_8009061C(&sp, 0x801A0000);
        func_80090358(0);
        func_8006DE58();
        D_800D5BD1 = 0;
        D_800D5BD0 = 2;
        D_800D5BAA = 0;
        break;
    }
}
