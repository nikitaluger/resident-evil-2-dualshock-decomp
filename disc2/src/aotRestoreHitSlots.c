/* identical to sceAotItemGet in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 gSceWorkVar;
extern s16 gSceWorkVar1;
extern s32 gOldFrontHitSlot;
extern s32 gOldUnderHitSlot;

/**
 * SCE AOT handler 0 (first entry of gSceAotHandlers): restores the saved front and underfoot AOT hit
 * slot indices into SCE work words 0 and 1 (the SaveData F_atari/U_atari fields). Ignores its argument
 * and always returns 0.
 */
s32 aotRestoreHitSlots(void) {
    gSceWorkVar = (s16) gOldFrontHitSlot;
    gSceWorkVar1 = (s16) gOldUnderHitSlot;
    return 0;
}
