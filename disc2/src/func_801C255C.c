/* identical to func_801C255C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_801C227C(void);
void func_801C2880(s32 arg0);
void func_801C29B0(s32 arg0);
u32 func_801C22F4(u32 arg0, u8 *arg1, u32 *arg2);
extern u8 D_801C35D8[];
extern u8 D_801C3630[];
extern u8 D_801C3678[];
extern u32 D_801C3B60;
struct S801C3B90 {
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    u8 pad44[0x780];
    s8 f784;
};
extern struct S801C3B50 {
    u8 pad00[0x14];
    u8 pad14[0x2C];
    struct S801C3B90 sub;
} D_801C3B50;

void func_801C255C(void) {
    struct S801C3B90 *p = &D_801C3B50.sub;

    switch (p->f42) {
    case 0:
        func_801C227C();
        D_801C3B60 = 0;
        p->f42 = 1;
        break;
    case 1:
        func_801C22F4(1, D_801C35D8 + 0x8 + p->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            p->f42 = 2;
        }
        break;
    case 2:
        func_801C22F4(1, D_801C35D8 + 0x26 + p->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            p->f42 = 3;
        }
        break;
    case 3:
        func_801C22F4(1, D_801C35D8 + 0x44 + p->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            p->f42 = 4;
        }
        break;
    case 4:
        func_801C22F4(1, D_801C3630 + 0xA + p->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            p->f42 = 5;
        }
        break;
    case 5:
        func_801C22F4(1, D_801C3630 + 0x28 + p->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            p->f42 = 6;
        }
        break;
    case 6:
        func_801C22F4(1, D_801C3630 + 0x46 + p->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            if (p->f784 == 3 || p->f784 == 0) {
                p->f42 = 8;
            } else {
                p->f42 = 7;
            }
        }
        break;
    case 7:
        func_801C22F4(1, D_801C3678 + 0x1C + p->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            p->f42 = 8;
        }
        break;
    case 8:
        break;
    default:
        break;
    }
    if (D_801C3B60 != 0) {
        D_801C3B60 = 0;
    }
    func_801C2880(1);
    func_801C29B0(0x8D);
}
