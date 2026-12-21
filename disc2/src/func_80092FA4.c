/* identical to func_80092FEC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 analyzeTmdObject();
extern char g_pTmdVertex[];
extern char g_pTmdNormal[];
extern char g_pTmdPrim[];
extern s32 D_800C4028;

void func_80092FA4(s32 arg0, s32 arg1) {
    D_800C4028 = analyzeTmdObject(arg0, arg1, g_pTmdPrim, g_pTmdVertex, g_pTmdNormal);
}
