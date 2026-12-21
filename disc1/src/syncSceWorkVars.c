/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 gSceWorkVars;
extern s16 gSceWorkVar1;
extern s32 gSceWorkSrc0;
extern s32 gSceWorkSrc1;

/* Copies two s32 SCE source values into two s16 work vars (truncated); returns 0. Called through a pointer/table, no direct callers. */ s32 syncSceWorkVars(void) {
    gSceWorkVars = (s16) gSceWorkSrc0;
    gSceWorkVar1 = (s16) gSceWorkSrc1;
    return 0;
}
