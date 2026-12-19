/* identical to func_80054884 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8002C7C8(void);
extern u16 D_800D47D8[];
extern s8 D_800D8C81;
extern s8 D_800DFBD3;

void func_8005485C(u16 arg0) {
    u16 temp_v1;

    temp_v1 = D_800D47D8[0];
    D_800D47D8[0] = arg0;
    D_800DFBD3 = 1;
    D_800D8C81 = (s8) temp_v1;
    func_8002C7C8();
}
