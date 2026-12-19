/* identical to func_8002AB84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 D_8009D9B0[];
extern s32 D_8009DAF0;
extern s32 D_8009DAF4;
extern s32 D_8009DAF8;
extern u8 *D_800DFBC8;
extern u8 D_800DFD20[];
void func_8002ADDC(void);
s32 func_8002AC94(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8002AE10(s32 arg0, s32 arg1);

void func_8002AB84(s32 arg0, s32 arg1) {
    s32 temp_s2;
    s32 var_s0;
    s32 var_s1;
    u8 temp_v0;

    temp_v0 = D_800DFD20[2] + D_8009DAF8;
    D_800DFD20[2] = temp_v0;
    temp_s2 = *(s16 *)(D_800DFBC8 + 0xA);
    var_s1 = temp_v0 & 0xFF;
    func_8002AE10(0, 7);
    var_s0 = 0;
    do {
        var_s1 = (var_s1 + D_8009DAF4) & 0xFF;
        func_8002AC94(var_s0, -arg0, (D_8009D9B0[var_s1] / D_8009DAF0) + arg1, temp_s2);
        var_s0 += 1;
    } while (var_s0 != 0xF0);
    func_8002ADDC();
}
