/* identical to func_80092A28 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_800861B8(s32 arg0);
void func_80092F00(s8 *arg0, s8 arg1, s32 arg2);
s32 func_80092E24(s32 arg0);
extern volatile s32 *D_800B2790;
extern volatile s32 *D_800B279C;
extern volatile s32 *D_800B27AC;
extern s32 D_800B27C0;
extern volatile s32 D_800B27C4;
extern s32 D_800B27D0;
extern s8 D_800C3F14[];
extern s8 D_800E8950[];

s32 func_800929E0(s32 arg0) {
    s32 temp_v1;
    s32 var_v0;
    s32 temp_v0;

    temp_v0 = func_800861B8(0U);
    D_800B27C4 = 0;
    D_800B27D0 = (s32) temp_v0;
    D_800B27C0 = D_800B27C4;
    temp_v1 = arg0 & 7;
    switch (temp_v1) {
    case 0:
    case 5:
        *D_800B279C = 0x401;
        *D_800B27AC |= 0x800;
        *D_800B2790 = 0;
        func_80092F00(&D_800C3F14[0], 0, 0x100);
        func_80092F00(&D_800E8950[0], 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_800B279C = 0x401;
        *D_800B27AC |= 0x800;
        *D_800B2790 = 0x02000000;
        *D_800B2790 = 0x01000000;
        break;
    default:
        break;
    }
    func_800861B8(D_800B27D0);
    if (!(arg0 & 7)) {
        return func_80092E24(arg0);
    }
    return 0;
}
