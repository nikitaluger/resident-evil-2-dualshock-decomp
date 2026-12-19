/* identical to func_80051514 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800772C4(s32, u32);
s32 func_80077318(s32, u32);
s32 func_8002FE54(s32, s32, s32, s32);
s32 func_8005BA00(s32, s32);
s32 func_800696CC(u8);
s32 func_800516F0(void);

extern s32 D_800CC1A0;
extern void *D_800CE508;
extern s32 D_800CFB90;
extern s32 D_800CFB94;
extern s32 D_800CFD94;
extern void *D_800CFDD0;
extern s8 D_800DF300;
extern u8 D_800E86F7;

s32 func_800514EC(void *arg0) {
    u8 *base;
    u8 *p;
    s32 temp_v0;
    s32 var_a2;
    u8 temp_a1;
    s32 temp_s0;

    p = arg0;
    base = (u8 *) &D_800CC1A0;
    if (D_800CFD94 != 0) {
        return 0;
    }
    if (((D_800CFB90 & 0x90000000) == 0x90000000) && ((*(s32 *)D_800CFDD0 & 1) != 0) && ((*(u16 *)((u8 *)D_800CFDD0 + 0x21C) & 0x2000) != 0)) {
        var_a2 = 8;
        func_8002FE54(0, 0x100, var_a2, 0xFF000000);
        return 0;
    }
    temp_a1 = p[0xF];
    if (temp_a1 & 0x80) {
        if (func_80077318((s32)(base + 0x884C), temp_a1 & 0x3F) == 0) {
            temp_s0 = p[0x10];
            if (temp_s0 == 0xFE) {
                func_8002FE54(0, 0x100, 0xA, 0xFF000000);
                func_8005BA00(0x02260000, 0);
                goto do_7730c;
            }
            if (temp_s0 == 0xFF) {
                func_8005BA00(0x02160000, 0);
                var_a2 = 0xB;
                func_8002FE54(0, 0x100, var_a2, 0xFF000000);
                return 0;
            }
            temp_v0 = func_800696CC(temp_s0);
            if (temp_v0 >= 0) {
                D_800E86F7 = temp_s0;
                func_8002FE54(0, 0x100, 5, 0xFF000000);
                func_8005BA00(0x02250000, 0);
                *(void **)(base + 0x82B0) = (void *) &func_800516F0;
                *(s8 *)(base + 0x8061) = (s8)(temp_v0 + 1);
do_7730c:
                func_800772C4((s32)(base + 0x884C), p[0xF] & 0x3F);
                return 0;
            }
            func_8005BA00(0x02160000, 0);
            var_a2 = temp_s0 - 0x4C;
            func_8002FE54(0, 0x100, var_a2, 0xFF000000);
            return 0;
        }
    }
    D_800DF300 = 1;
    D_800CE508 = arg0;
    D_800CFB94 |= 0xFF000000;
    return 0;
}
