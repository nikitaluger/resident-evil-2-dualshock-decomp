/* identical to func_8001BD38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008F7A4(s32, s32, s32, s32);
s32 func_8008F7E0(s32, s32);
void func_80090358(s32);
s32 func_80092F2C(s32);
s32 func_80092F3C(s32);
s32 func_8009061C(s32, s32);
extern void *D_800D4C90[];
extern u8 D_800EAE08;

typedef struct {
    s32 w0;
    s32 *pA;
    s32 *pB;
    s32 *pC;
    s32 *pD;
    s32 w5;
    s32 vals[8];
} S1BD38Loc;

void func_8001BD38(s32 *arg0, s32 arg1) {
    S1BD38Loc loc;
    s32 *var_a0;
    s32 *first_p;
    u8 *inner_p;
    s32 var_s2;
    s32 var_s4;
    s32 var_s5;
    u32 var_s1;
    u8 *var_s3;
    s32 var_a2;
    void *temp_s0;
    s32 *base_s6;

    var_a0 = arg0;
    var_s1 = 0;
    first_p = (s32 *)&loc;
    do {
        var_a0 -= 1;
        var_s1 += 1;
        var_a2 = arg1 + *var_a0;
        first_p[6] = var_a2;
        first_p += 1;
    } while (var_s1 < 8U);

    var_s5 = 0xF;
    var_s2 = 0;
    var_s4 = 0x1E0;
    var_s1 = 0;
    base_s6 = (s32 *)&loc;
    var_s3 = &D_800EAE08;

    while (var_s1 < 8U) {
        if (*var_s3 == 0xFF) {
            break;
        }
        func_80092F2C(base_s6[var_s1 + 6]);
        func_80092F3C((s32)base_s6);
        if ((u32)(var_s2 + *(s16 *)((u8 *)loc.pC + 6)) >= 0x101U) {
            var_s5 -= 1;
            var_s2 = 0;
        }
        *(s32 *)loc.pC = (var_s2 << 0x10) + (var_s5 << 6);
        func_8009061C((s32)loc.pC, (s32)loc.pD);
        func_80090358(0);
        if (loc.pB != 0) {
            *loc.pA = (var_s4 << 0x10) + 0x120;
            func_8009061C((s32)loc.pA, (s32)loc.pB);
            func_80090358(0);
        }
        temp_s0 = D_800D4C90[*var_s3];
        *(s16 *)((u8 *)temp_s0 + 4) = func_8008F7E0(0x120, var_s4);
        *(s8 *)((u8 *)temp_s0 + 6) = func_8008F7A4(0, 0, *(s16 *)loc.pC, *((s16 *)loc.pC + 1));
        var_a2 = *(u16 *)((u8 *)temp_s0 + 2);
        inner_p = (u8 *)((*(u16 *)temp_s0 * 8) + (s32)temp_s0 + 9);
        do {
            var_a2 -= 1;
            *inner_p += var_s2;
            inner_p += 4;
        } while (var_a2 != 0);
        var_s3 += 1;
        var_s1 += 1;
        var_s2 += *(s16 *)((u8 *)loc.pC + 6);
        var_s4 += *(s16 *)((u8 *)loc.pA + 6);
    }
}
