/* identical to func_80190300 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8002C2B0();
void func_8002C324();
void func_80190D4C();
extern u16 D_800CE2BE;
extern u8 D_80197018[];
extern u8 D_8019701A;
extern s16 D_80197028;
extern s16 D_8019702A;

void func_80190300(void) {
    u8 *p;

    p = D_80197018;
    func_8002C2B0(3, D_8019702A << 7, 0, 0);
    if (D_800CE2BE & 0x9FF) {
        D_80197028 = 0x20;
        D_8019701A = 1;
    }
    if (D_8019701A == 0) {
        D_8019702A = (u16)D_8019702A - 4;
    } else {
        D_8019702A = (u16)D_8019702A - 0x20;
    }
    if (*(s16 *)(p + 0x12) <= 0) {
        if (p[2] == 0) {
            *(s16 *)(p + 0x10) = 0x20;
        }
        *(s16 *)(p + 0x12) = 0;
        p[2] = 0;
        p[1] += 1;
        func_8002C324(3);
    }
    func_80190D4C(0, p[2], 0, 0);
}
