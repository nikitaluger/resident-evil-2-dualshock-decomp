/* identical to func_800501BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct Arg0 {
    s32 f0;
    s32 f4;
    s32 f8;
};

struct Arg1 {
    s16 f0;
    s16 f2;
    u16 f4;
    u16 f6;
};

extern s32 D_8001113C[];

s32 func_80050FA0(void *arg0);
int func_80050F58(void *pSca_dat);
u32 func_800504B4(s32 *pM);
u32 func_8005042C(s32 *arg0);
s32 func_80050394(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

s32 func_80050194(struct Arg0 *arg0, struct Arg1 *arg1, s32 *arg2, s32 arg3) {
    s32 f0;
    s32 f2;
    u16 f4;
    u16 f6;
    s32 lvl;
    s32 diff;
    s32 result;

    f0 = arg1->f0;
    lvl = func_80050F58(arg1);
    f2 = arg1->f2;
    f4 = arg1->f4;
    diff = func_80050FA0(arg1) - lvl;
    f6 = arg1->f6;
    if (arg3 != 0) {
        switch (func_800504B4(arg2)) {
        case 0:
            return func_80050394(arg0->f0, arg0->f8, f0, f2, f4, f6) & 0xFFFF;
        case 1:
            return (-(func_80050394(arg0->f0, arg0->f8, f0, f2, f4, f6) & 0xFFFF)) & 3;
        case 2:
            return func_80050394(arg0->f8, arg0->f4, f2, lvl, f6, diff) & 0xFFFF;
        case 3:
            return (-(func_80050394(arg0->f8, arg0->f4, f2, lvl, f6, diff) & 0xFFFF)) & 3;
        case 4:
            return func_80050394(arg0->f4, arg0->f0, lvl, f0, diff, f4) & 0xFFFF;
        case 5:
            return (-(func_80050394(arg0->f4, arg0->f0, lvl, f0, diff, f4) & 0xFFFF)) & 3;
        }
    } else {
        switch (func_8005042C(arg2)) {
        case 0:
            return func_80050394(arg0->f0, arg0->f8, f0, f2, f4, f6) & 0xFFFF;
        case 1:
            return func_80050394(arg0->f8, arg0->f4, f2, lvl, f6, diff) & 0xFFFF;
        case 2:
            result = func_80050394(arg0->f4, arg0->f0, lvl, f0, diff, f4) & 0xFFFF;
            break;
        default:
            return 2;
        }
        return result;
    }
}
