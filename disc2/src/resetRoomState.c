/* identical to func_80052E20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 D_800CFB98;
extern s32 D_800CFB9C;
extern s32 D_800CFBA0;
extern s32 D_800CFBA4;
extern s16 gSceWorkVar;
extern s16 gSceWorkVar1;
extern s16 D_800D47A8;
extern s16 D_800D47AA;
extern s32 D_800D4830;
extern s8 gMizuDivCtr;

/**
 * Resets room-scene runtime state by clearing script work-variable slots to -1 and zeroing the related
 * room counters and flags.
 */
void resetRoomState(void) {
    gSceWorkVar = -1;
    gSceWorkVar1 = -1;
    D_800D47A8 = -1;
    D_800D47AA = -1;
    D_800D4830 = 0;
    D_800CFB98 = 0;
    D_800CFB9C = 0;
    D_800CFBA0 = 0;
    D_800CFBA4 = 0;
    gMizuDivCtr = 0;
}
