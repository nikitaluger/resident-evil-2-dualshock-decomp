/* identical to func_80086634 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8009573C();
s32 EnterCriticalSection();
extern u16 gInterruptEnv[];
extern u16 gInterruptMaskSave;
extern s32 gDmaControlSave;
extern u16 *g_pIntStatusReg;
extern u16 *gInterruptMaskReg;
extern volatile s32 *gDmaControlReg;

/**
 * Tears down the interrupt environment: saves and clears interrupt/DMA state, disables interrupts, and
 * marks the environment inactive.
 */
u16 *resetEntryIntEnv(void) {
    u16 *intrEnv = gInterruptEnv;
    volatile u16 *intMaskReg;
    u16 *intStatusReg;
    volatile s32 *dmaControlReg;
    u16 *result;
    if (*intrEnv == 0) return NULL;
    EnterCriticalSection();
    intMaskReg = gInterruptMaskReg;
    intStatusReg = g_pIntStatusReg;
    gInterruptMaskSave = *intMaskReg;
    gDmaControlSave = *gDmaControlReg;
    *intMaskReg = 0;
    *intStatusReg = *intMaskReg;
    dmaControlReg = gDmaControlReg;
    *dmaControlReg &= 0x77777777;
    func_8009573C(dmaControlReg);
    result = intrEnv;
    *result = 0;
    return result;
}
