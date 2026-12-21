/* identical to func_800866E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 setupInterruptEnvEntry();
s32 ExitCriticalSection();
extern u16 gInterruptEnv[];
extern u16 gInterruptMaskSave;
extern s32 gDmaControlSave;
extern u16 *gInterruptMaskReg;
extern volatile s32 *gDmaControlReg;

/* Claims a free interrupt environment entry: if env[0] is already in use returns NULL; otherwise sets up the entry at +0x1C, marks it in use, restores the saved interrupt mask and DMA control register, exits the critical section, and returns the entry pointer. */ u16 *claimInterruptEnv(void) {
    u16 *env = gInterruptEnv;
    u16 *maskReg;
    if (*env != 0) return NULL;
    setupInterruptEnvEntry(env + 0x1C);
    *env = 1;
    maskReg = gInterruptMaskReg;
    *maskReg = gInterruptMaskSave;
    *gDmaControlReg = gDmaControlSave;
    ExitCriticalSection(maskReg);
    return env;
}
