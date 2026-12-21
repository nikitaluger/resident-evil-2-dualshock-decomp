s32 ResetEntryInt();
s32 EnterCriticalSection();
extern u16 gInterruptEnv[];
extern u16 gSavedIntMask;
extern s32 gSavedDpcr;
extern u16 *gIntStatusPtr;
extern u16 *gIntMaskPtr;
extern volatile s32 *pDmaDpcr;

/**
 * Tears down the installed entry-interrupt environment: it masks all interrupts,
 * saves I_MASK and DPCR, acknowledges pending IRQs, disables the DMA channels,
 * resets the entry interrupt handler and clears the installed flag. Returns the
 * environment pointer, or NULL when it was not installed.
 */
u16 *resetEntryIntEnv(void) {
    u16 *p = gInterruptEnv;
    volatile u16 *q;
    u16 *q0;
    volatile s32 *q8;
    u16 *ret;
    if (*p == 0) return NULL;
    EnterCriticalSection();
    q = gIntMaskPtr;
    q0 = gIntStatusPtr;
    gSavedIntMask = *q;
    gSavedDpcr = *pDmaDpcr;
    *q = 0;
    *q0 = *q;
    q8 = pDmaDpcr;
    *q8 &= 0x77777777;
    ResetEntryInt(q8);
    ret = p;
    *ret = 0;
    return ret;
}
