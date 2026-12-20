/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void func_8002AEC8();
void func_8002C610();
void func_80086084();
void func_800953CC();
void func_80095CA4();
s32 func_800128C4();
s32 initMojiDisplay();
s32 func_80031CC0();
s32 func_80031F6C();
s32 func_800783B4();
s32 func_8008D26C();
s32 func_8008F6F8();
s32 func_8008F7B0();
s32 resetGraph();
s32 func_80090178();
s32 initDrawModePrim();
s32 func_80095368();
s32 func_80095378();
s32 padInitDirect();
extern char gGame[];
extern s8 gCbufId;
extern s8 D_800CE5E1;
extern s32 gSystemFlg;
extern char D_800DFAE0[];
extern s8 D_800DFAF6;
extern s8 D_800DFAF7;
extern s8 D_800DFB8E;
extern s8 D_800DFB8F;
extern s32 D_800DFD4C;
extern s32 D_800DFD50;
extern s8 D_800DFD56;
extern s8 D_800E8768;
extern s8 gVolumeBgm;
extern s32 func_8002B6AC[];
extern s32 initTexDisplayResources;

/**
 * One-time boot initialisation (Init_system in the main loop): resets the GPU/CD callbacks, sets up
 * the display and drawing environments and ordering tables, initialises the global work area, and
 * registers the main, sub and aux task entry points.
 */
void initSystem(void) {
    s32 pad[6];
    char *pGame;
    func_80031CC0();
    gSystemFlg |= 0x40;
    func_80086084();
    func_80090178(0);
    func_8008D26C();
    func_800128C4();
    func_8008F6F8(D_800DFAE0, 0, 0, 0x140, 0xF0);
    func_8008F6F8(D_800DFAE0 + 0x98, 0, 0xF0, 0x140, 0xF0);
    func_8008F7B0(D_800DFAE0 + 0x5C, 0, 0xF0, 0x140, 0xF0);
    func_8008F7B0(D_800DFAE0 + 0xF4, 0, 0, 0x140, 0xF0);
    D_800DFB8F = 1;
    D_800DFAF7 = 1;
    D_800DFB8E = 0;
    D_800DFAF6 = 0;
    func_80095378(0);
    func_800953CC();
    func_80095368();
    pGame = gGame;
    padInitDirect(pGame + 0x20CC, pGame + 0x20F0);
    func_80095CA4();
    initDrawModePrim(D_800DFAE0 + 0x70, 0, 0, 0xC0, 0);
    initDrawModePrim(D_800DFAE0 + 0x108, 0, 0, 0xC0, 0);
    initDrawModePrim(D_800DFAE0 + 0x7C, 0, 0, 0x80, 0);
    initDrawModePrim(D_800DFAE0 + 0x114, 0, 0, 0x80, 0);
    func_8002C610();
    gCbufId = 0;
    D_800E8768 = 0x64;
    gVolumeBgm = 0x64;
    D_800CE5E1 = 0;
    D_800DFD56 = 0;
    D_800DFD4C = 0;
    D_800DFD50 = 0xF00140;
    initMojiDisplay();
    func_800783B4();
    func_8002AEC8();
    func_80031F6C(0, &initTexDisplayResources);
    func_80031F6C(1, &func_8002B6AC[0]);
    func_80031F6C(2, &func_8002B6AC[0]);
    resetGraph(0);
}
