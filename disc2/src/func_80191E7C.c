/* identical to func_80191E64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad00[1];
    s8 f01;
    s8 f02;
    s8 f03;
    u8 pad04[0xC];
    s16 f10;
    u8 pad12[2];
    s16 f14;
} S_func_80191E64;

void func_8002C1A0(s32, s32, s32, s32);
void func_8002C2B0(s32, s16, s32, s32);
s32 func_8002C350(s32);
void func_8005BA00(s32, s32);
void func_801952F0(void);

extern u16 D_800CE2BE[];
extern S_func_80191E64 D_80197018;
extern u16 D_8019702A;
extern u16 D_8019702C;
extern s16 D_80197054;
extern s16 D_80197056;
extern s16 D_80197058;

void func_80191E7C(void) {
    S_func_80191E64 *p;

    p = &D_80197018;
    D_8019702A += D_8019702C;
    func_8002C1A0(0x200, 0, 7, 1);
    func_8002C2B0(0, (s16)D_8019702A, 0, 0);
    if (func_8002C350(0) != 0) {
        D_8019702C = 0;
        { s32 t; t = -1; D_8019702A = t; }
    }
    if (((D_800CE2BE[0] & 0x9FF) != 0) || (func_8002C350(0) != 0)) {
        if ((D_800CE2BE[0] & 0x9FF) != 0) {
            D_80197058 = 0x80;
            D_80197054 = 0x80;
            D_80197056 = 0;
            if ((D_800CE2BE[0] & 0x9FF) != 0) {
                func_8005BA00(0x04060000, 0);
            }
        }
        p->f14 = -0x1000;
        p->f10 = 0;
        p->f01 = 1;
        p->f02 = 0;
        p->f03 = 0;
    }
    func_801952F0();
}
