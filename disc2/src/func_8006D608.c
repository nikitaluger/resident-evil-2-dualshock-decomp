/* identical to func_8006D650 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80077318(s32 arg0, u32 arg1);
void func_8005BA00(s32 arg0, s32 arg1);
u32 func_80012FB8(u32 arg0, u32 *arg1, u32 arg2, u8 *arg3);
void func_8009061C(s16 *arg0, s32 arg1);
void func_80090358(s32 arg0);
void func_8006DE58(void);
void func_8006E0D8(void);
s32 func_8006E7A8(u32 arg0, u32 room);
void func_80075224(void);
extern u8 D_800D5BA8;
extern u8 D_800D5BAA;
extern u8 D_800D5BBE;
extern u8 D_800CC1A0[];
extern s32 D_800CFB2C[];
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
extern s16 D_800D47D4;
extern s16 D_800D47D6;

void func_8006D608(void) {
    u8 *pBF0;
    u8 *pCC;
    s32 *pCF;
    u8 temp_s2;
    u8 temp_a1;
    s32 temp_v1_0;
    s32 temp_v1_4;
    s32 temp_a2_0;
    s32 temp_a2_4;
    s32 temp_v0;
    struct {
        s16 f0;
        s16 f2;
        s16 f4;
        s16 f6;
    } sp;

    pBF0 = &D_800D5BA8;
    pCC = D_800CC1A0;
    D_800D5BBE = 0;
    switch (D_800D5BAA) {
    case 0:
        temp_a1 = func_8006E7A8(D_800D47D4, D_800D47D6);
        *(pBF0 + 0x1A) = temp_a1;
        temp_a2_0 = *(u16 *)(D_800AA9FA + (*(pBF0 + 0x1A) << 3)) * 8;
        temp_v1_0 = (D_80098DBA << 0x10) + D_80098DB8;
        D_800D52D4 = 0xAB;
        D_800D52CC = temp_v1_0;
        D_800D52C0 = *(s32 *)(D_800A93D0 + temp_a2_0);
        D_800D52D6 = *(D_800A93D7 + temp_a2_0);
        D_800D52CC = temp_v1_0 + ((*(D_800A93D6 + temp_a2_0) << 0x10) + *(u16 *)(D_800A93D4 + temp_a2_0));
        func_80012FB8(0xAB, (u32 *)0x801A0000, 2, D_80011C88);
        sp.f0 = 0x1C0;
        sp.f2 = 0x100;
        sp.f4 = 0x40;
        sp.f6 = 0x100;
        func_8009061C(&sp, 0x801A0000);
        func_80090358(0);
        *(pBF0 + 2) = 1;
        *(pBF0 + 3) = 0;
        *(s16 *)(pBF0 + 0x58) = 0;
        *(s16 *)(pBF0 + 0x5A) = 0;
        func_8006DE58();
        break;
    case 1:
        if ((*(pBF0 + 3))++ >= 0xD) {
            *(pBF0 + 2) = 3;
            *(pBF0 + 3) = 0;
            func_8005BA00(0x04090000, 0);
        }
        *(u16 *)(pBF0 + 0x3C) -= 0x16;
        *(u16 *)(pBF0 + 0x46) -= 0x13;
        *(u16 *)(pBF0 + 0x34) += 0x15;
        *(u16 *)(pBF0 + 0x3A) += 0x15;
        break;
    case 2:
        if ((*(pBF0 + 3))++ >= 0xD) {
            *(pBF0 + 1) = 2;
            *(pBF0 + 2) = 0;
            *(pBF0 + 3) = 0;
        }
        *(u16 *)(pBF0 + 0x3C) += 0x16;
        *(u16 *)(pBF0 + 0x46) += 0x13;
        *(u16 *)(pBF0 + 0x34) -= 0x15;
        *(u16 *)(pBF0 + 0x3A) -= 0x15;
        break;
    case 3:
        temp_s2 = *(pBF0 + 0x1A);
        if (*(pBF0 + 0x29) != 0) {
            if (*(pBF0 + 0x28) < 0xA) {
                *(pBF0 + 0x29) = 0;
            }
            *(pBF0 + 0x28) -= 2;
        } else {
            if (*(pBF0 + 0x28) >= 0x51) {
                *(pBF0 + 0x29) = 1;
            }
            *(pBF0 + 0x28) += 2;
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
                *(pBF0 + 2) = 4;
                func_8005BA00(0x04040000, 0);
            }
        }
        if (*(s32 *)(pCC + 0x2128) & 0x2000) {
            *(pBF0 + 2) = 2;
            func_8005BA00(0x04050000, 0);
        }
        if (*(pBF0 + 2) == 3) {
            func_8006E0D8();
        }
        break;
    case 4:
        temp_a2_4 = *(u16 *)(D_800AA9FA + (*(pBF0 + 0x1A) << 3));
        temp_a2_4 <<= 3;
        temp_v1_4 = (D_80098DBA << 0x10) + D_80098DB8;
        D_800D52D4 = 0xAB;
        D_800D52CC = temp_v1_4;
        D_800D52C0 = *(s32 *)(D_800A93D0 + temp_a2_4);
        D_800D52D6 = *(D_800A93D7 + temp_a2_4);
        D_800D52CC = temp_v1_4 + ((*(D_800A93D6 + temp_a2_4) << 0x10) + *(u16 *)(D_800A93D4 + temp_a2_4));
        func_80012FB8(0xAB, (u32 *)0x801A0000, 2, D_80011C88);
        sp.f0 = 0x1C0;
        sp.f2 = 0x100;
        sp.f4 = 0x40;
        sp.f6 = 0x100;
        func_8009061C(&sp, 0x801A0000);
        func_80090358(0);
        func_8006DE58();
        *(pBF0 + 0x28) = 2;
        *(pBF0 + 0x29) = 0;
        *(pBF0 + 0x2) = 3;
        break;
    }
    func_80075224();
}
