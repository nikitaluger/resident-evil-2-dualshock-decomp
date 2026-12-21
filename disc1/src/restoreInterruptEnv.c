s32 HookEntryInt();
s32 ExitCriticalSection();
extern u16 gInterruptEnv[];
extern u16 gSavedIntMask;
extern s32 gSavedDpcr;
extern u16 *gIntMaskPtr;
extern volatile s32 *pDmaDpcr;

/**
 * Re-activates the interrupt environment: if the entry interrupt hook is not
 * installed yet, hooks it and marks the environment active, then restores the
 * saved IRQ mask and DMA DPCR and leaves the critical section. Returns the
 * environment block, or NULL when it was already active.
 */
u16 *restoreInterruptEnv(void) {
    u16 *env = gInterruptEnv;
    u16 *pMask;

    if (*env != 0) return NULL;
    HookEntryInt(env + 0x1C);
    *env = 1;
    pMask = gIntMaskPtr;
    *pMask = gSavedIntMask;
    *pDmaDpcr = gSavedDpcr;
    ExitCriticalSection(pMask);
    return env;
}
