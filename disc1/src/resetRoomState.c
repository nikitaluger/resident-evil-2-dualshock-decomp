/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800CFBE0;
extern s32 D_800CFBE4;
extern s32 D_800CFBE8;
extern s32 D_800CFBEC;
extern s16 D_800D47EC;
extern s16 D_800D47EE;
extern s16 D_800D47F0;
extern s16 D_800D47F2;
extern s32 D_800D4878;
extern s8 D_800D8CCE;

void resetRoomState(void) {
    D_800D47EC = -1;
    D_800D47EE = -1;
    D_800D47F0 = -1;
    D_800D47F2 = -1;
    D_800D4878 = 0;
    D_800CFBE0 = 0;
    D_800CFBE4 = 0;
    D_800CFBE8 = 0;
    D_800CFBEC = 0;
    D_800D8CCE = 0;
}
