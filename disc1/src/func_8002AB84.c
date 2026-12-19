extern s8 D_8009D9F4[];
extern s32 D_8009DB34;
extern s32 D_8009DB38;
extern s32 D_8009DB3C;
extern u8 *D_800DFC10;
extern u8 D_800DFD68[];
void func_8002ADDC(void);
s32 func_8002AC94(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8002AE10(s32 arg0, s32 arg1);

void func_8002AB84(s32 arg0, s32 arg1) {
    s32 temp_s2;
    s32 var_s0;
    s32 var_s1;
    u8 temp_v0;

    temp_v0 = D_800DFD68[2] + D_8009DB3C;
    D_800DFD68[2] = temp_v0;
    temp_s2 = *(s16 *)(D_800DFC10 + 0xA);
    var_s1 = temp_v0 & 0xFF;
    func_8002AE10(0, 7);
    var_s0 = 0;
    do {
        var_s1 = (var_s1 + D_8009DB38) & 0xFF;
        func_8002AC94(var_s0, -arg0, (D_8009D9F4[var_s1] / D_8009DB34) + arg1, temp_s2);
        var_s0 += 1;
    } while (var_s0 != 0xF0);
    func_8002ADDC();
}
