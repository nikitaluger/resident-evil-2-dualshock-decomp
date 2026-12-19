/* identical to func_801934BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad00[1];
    u8 f01;
    u8 pad02[0x10];
    s16 f12;
    s16 f14;
} S_80197000;

extern S_80197000 D_80197018;
extern u8 D_80197019;
extern u8 D_8019701A;
extern u8 D_80197023;
extern u8 D_80197024;
extern u16 D_8019702A;
extern u16 D_8019702C;
extern u16 D_800CE2BE;

void func_8002C2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 func_8002C350(s32 arg0);
void func_8005BA00(s32 arg0, s32 arg1);
void func_80195178(s32 arg0, s32 arg1, s32 arg2);

void func_801934D4(void) {
    S_80197000 *p;
    u16 temp_v0_2;
    s32 temp_a0;
    u8 temp_v0;
    u8 temp_v0_3;

    func_8002C2B0(3, 0x7C00, 0, 0);
    p = &D_80197018;
    switch (D_8019701A) {
    case 0:
        temp_v0 = D_80197023 + 2;
        D_80197023 = temp_v0;
        func_80195178(0, temp_v0 & 0xFF, 1);
        if (D_80197023 >= 0x80U) {
            D_80197023 = 0x80;
            D_8019701A++;
        }
        break;
    case 1:
        temp_v0_3 = D_80197024 + 1;
        D_80197024 = temp_v0_3;
        func_80195178(temp_v0_3 & 0xFF, 0x80, 1);
        if (D_80197024 >= 0x80U) {
            D_80197024 = 0x80;
            temp_a0 = -0x100;
            D_8019702C = temp_a0;
            D_8019702A = 0x5A00;
            D_8019701A++;
        }
        break;
    case 2:
        func_80195178(0x80, 0x80, 1);
        temp_v0_2 = D_8019702A + D_8019702C;
        D_8019702A = temp_v0_2;
        func_8002C2B0(3, (s16) temp_v0_2, 0, 0);
        if (func_8002C350(3) != 0) {
            func_8005BA00(0x04060000, 0);
            {
                s32 t;
                t = -1;
                D_8019702A = t;
            }
            D_8019702C = 0;
            D_80197019 = 1;
        }
        break;
    }
    if (D_800CE2BE & 0x9FF) {
        func_8005BA00(0x04060000, 0);
        p->f14 = -0x1000;
        p->f01++;
        if (p->f12 == 0) {
            p->f12 = 0x5A00;
        }
    }
}
