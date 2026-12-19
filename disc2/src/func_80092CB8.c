/* identical to func_80092D00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
void func_8009884C();
s32 func_80085E58(s32);
s32 func_800861B8(s32);
extern s32 D_80012674;
extern s32 D_800126A8;
extern volatile s32 *D_800B2790;
extern volatile s32 *D_800B2794;
extern volatile s32 *D_800B279C;
extern volatile s32 *D_800B27AC;
extern volatile s32 D_800B27B0[];
extern volatile s32 D_800B27C0;
extern volatile s32 D_800B27C4;
extern s32 D_800B27D0;
extern volatile s32 D_800B27D4;
extern volatile s32 D_800B27D8;

s32 func_80092CB8(void) {
    s32 stat;
    s32 qa;
    s32 qb;
    s32 madr;
    s32 temp;

    if ((D_800B27D4 < func_80085E58(-1)) || (D_800B27D8++ > 0xF0000)) {
        stat = *D_800B2790;
        qa = D_800B27C0;
        qb = D_800B27C4;
        madr = *D_800B2794;
        func_8009884C(&D_80012674, (qa - qb) & 0x3F, *D_800B2790, *D_800B279C, madr);
        func_8009884C(&D_800126A8, D_800B27B0[0], D_800B27B0[1], D_800B27B0[2]);
        temp = func_800861B8(0);
        D_800B27C4 = 0;
        D_800B27C0 = D_800B27C4;
        D_800B27D0 = temp;
        *D_800B279C = 0x401;
        *D_800B27AC |= 0x800;
        *D_800B2790 = 0x02000000;
        *D_800B2790 = 0x01000000;
        func_800861B8(D_800B27D0);
        return -1;
    }
    return 0;
}
