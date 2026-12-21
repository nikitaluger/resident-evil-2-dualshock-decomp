/* Partial candidate from function #21474836494 in project #5; rechecked locally. */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gGameStatusFlags[];
extern s8 gCdXaState[];
extern s8 gCdXaRetryCount[];
extern s8 gCdTimeoutCount[];

/* CD-XA init state handler: clears gCdXaState, gCdXaRetryCount and gCdTimeoutCount, and clears bit 0x20 of gGameStatusFlags. Entry 0 of gCdXaHandlerTable. */ void updateCdXaInit(void) {
    gCdXaRetryCount[0] = 0;
    gCdXaState[0] = 0;
    gCdTimeoutCount[0] = 0;
    gGameStatusFlags[0] &= ~0x20;
}
