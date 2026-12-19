/* identical to Title_main_select in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80012FB8(s32 arg0, void *arg1, s32 arg2, void *arg3);
void func_8002C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8002C2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8002C350(s32 arg0);
void func_80031FB0(s32 arg0);
void func_8005BA00(s32 arg0, s32 arg1);
void func_80192428(void);
void func_801924E0(void);
void func_801926F8(void);
void func_80192AE0(void);
void func_80192E10(void);
void func_801952F0(void);
void func_80195418(void);
extern u16 D_800CE2BE;
extern s32 D_800CFB2C[];
extern u8 D_800CFB3F;
extern char D_800DF348[];
extern u16 D_80197028;
extern u16 D_8019702A[];
extern u16 D_8019702C;
extern u8 D_80197019;
extern u8 D_8019701A;
extern u8 D_8019701B;
extern u8 D_8019701E;
extern u16 D_80197054;
extern u16 D_80197056;
extern u16 D_80197058;
extern u8 jtbl_8019005C[];

void func_80192070(void) {
    s32 held;
    u16 *pKido;
    s32 *pUpd;

    pKido = D_8019702A;
    *pKido += D_8019702C;
    func_8002C1A0(0x200, 0, 7, 1);
    func_8002C2B0(0, *(s16 *)pKido, 0, 0);
    if (func_8002C350(0) != 0) {
        D_8019702C = 0;
        held = -1;
        *pKido = held;
    }
    D_80197028 += 1;
    if (D_80197028 >= 0x708) {
        if (D_80197028 == 0x708) {
            held = 0x100;
            D_8019702C = held;
            *pKido = 0;
        } else {
            if (func_8002C350(0) != 0) {
                func_8002C1A0(0x200, 0, 7, 1);
                func_8002C2B0(0, 0x7FFF, 0, 0);
                pUpd = D_800CFB2C;
                *pUpd |= 0x2000;
                func_80012FB8(D_800CFB3F + 0x1D7, D_800DF348, 0, jtbl_8019005C);
                D_800CFB3F++;
                if (2 < D_800CFB3F) {
                    D_800CFB3F = 0;
                }
                D_80197019 = 3;
            }
        }
        if ((D_800CE2BE & 0x9FF) != 0) {
            func_8005BA00(0x4050000, 0);
            D_80197028 = 0;
            held = -0x1000;
            D_8019702C = held;
            D_8019701B = 0;
        }
    } else {
        if (D_800CE2BE != 0) {
            D_80197058 = 0x80;
            D_80197054 = 0x80;
            D_80197056 = 0;
            D_80197028 = 0;
        }
        switch (D_8019701A) {
        case 0:
            func_801924E0();
            break;
        case 1:
            func_801926F8();
            break;
        case 2:
            func_80192E10();
            break;
        case 4:
            func_80192AE0();
            break;
        case 3:
            D_80197019 = D_8019701E + 2;
            if (D_80197019 != 5) {
                func_8005BA00(0x4000000, 0);
                func_8002C1A0(0x100, -0x800, 7, 1);
                while (func_8002C350(0) == 0) {
                    func_80192428();
                    func_80195418();
                    func_80031FB0(1);
                }
                func_8002C1A0(0x200, 0x80, 7, 1);
                func_8002C2B0(0, 0x200, 0x101010, 0);
                while (func_8002C350(0) == 0) {
                    func_80192428();
                    func_80195418();
                    func_80031FB0(1);
                }
            } else {
                func_8005BA00(0x4060000, 0);
                func_8002C1A0(0x200, 0x1800, 7, 1);
                func_8002C2B0(0, 0x200, 0x101010, 0);
                while (1) {
                    if (func_8002C350(0) != 0) {
                        break;
                    }
                    func_80195418();
                    func_80192428();
                    func_80031FB0(1);
                }
            }
            func_8002C1A0(0x200, 0, 7, 1);
            func_8002C2B0(0, 0x7FFF, 0xFFFFFF, 0);
            func_80031FB0(1);
            break;
        }
    }
    func_801952F0();
}
