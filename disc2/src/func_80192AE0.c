/* identical to func_80192AC8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CE2B8;
extern u16 D_800CE2BC;
extern s32 D_800CE2C8[];
extern s32 D_800CFB2C;
extern s32 D_80196FB0;
extern u8 D_80197018[];
extern s8 D_8019701A;
extern u8 D_8019701B;
extern s8 D_8019701C;
extern u8 D_8019701F;
extern s8 D_80197020;
extern s8 D_80197021;
extern u8 D_80197022;
extern u8 D_80197023;
extern u8 D_80197024;

void func_80039498(s32, s32);
void func_80039530(s32, s32, s32);
void func_800395D4(s32, s32, s32, s32);
void func_8005BA00(s32, s32);
void func_80194258(s32, s32, s32, s32);
void func_80194928(u8);
void func_8019640C(void);

void func_80192AE0(void) {
    u8 *p = D_80197018;
    u8 temp;
    u8 temp_3;

    switch (D_8019701B) {
    case 0:
        D_80197023 = 0x80;
        D_80197021 = 2;
        D_80197022 = 0;
        D_80197024 = 0;
        D_80197020 = 0;
        D_80196FB0 = 0;
        D_8019701B = 1;
        /* fallthrough */
    case 1:
        {
            u8 a = p[0xA];
            u8 b = p[0xB];
            u8 c = p[0xC];
            a++;
            b -= 0x10;
            c += 0x10;
            p[0xA] = a;
            temp = a;
            p[0xB] = b;
            p[0xC] = c;
            if ((temp & 0xFF) == 8) {
                p[0xB] = 0;
                p[0xC] = 0x80;
                p[3]++;
            }
        }
        break;
    case 2:
        if (D_800CFB2C < 0) {
            if ((D_800CE2BC & 0x4000) && (D_8019701F == 0)) {
                D_8019701F++;
                func_8005BA00(0x04040000, 0);
            }
            if ((D_800CE2BC & 0x1000) && (p[7] != 0)) {
                p[7]--;
                func_8005BA00(0x04040000, 0);
            }
        }
        func_8019640C();
        if (D_800CE2C8[0] & 0x2000) {
            func_8005BA00(0x04050000, 0);
            p[3] = 3;
        }
        if ((D_800CE2C8[0] & 0x1000) || (D_800CE2B8 & 0x800)) {
            if (p[7] == 0) {
                s32 mask = 0x80020;
                *(s8 *)(p + 6) = 1;
                *(s8 *)(p + 2) = 3;
                D_800CFB2C = (D_800CFB2C | mask) | 0x20000;
                func_80039498(7, 0);
                func_80039530(9, 0xFF, 0);
                func_800395D4(4, 0xFF, 0x3C, 0xA);
            } else {
                func_8005BA00(0x04050000, 0);
                p[3] = 3;
            }
        }
        break;
    case 3:
        D_80196FB0 = 1;
        D_80197020 = 0;
        temp_3 = D_80197022 - 1;
        D_80197022 = temp_3;
        D_80197023 += 0x10;
        D_80197024 -= 0x10;
        if (!(temp_3 & 0xFF)) {
            D_80197023 = 0x80;
            D_80197024 = 0;
            D_8019701F = 2;
            D_8019701A = 0;
            D_8019701B = 0;
            D_8019701C = 0;
        }
        break;
    }

    func_80194928(p[7]);
    func_80194258(2, 2, 0x21, D_80196FB0);
}
