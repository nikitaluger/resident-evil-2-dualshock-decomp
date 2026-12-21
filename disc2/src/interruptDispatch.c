/* identical to func_800862F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct InterruptEnvironment {
    u16 interruptsInitialized;
    s16 inInterrupt;
    void (*handlers[11])(void);
    u16 enabledInterruptsMask;
};
extern struct InterruptEnvironment gInterruptEnv;
extern volatile u16 *g_pIntStatusReg;
extern volatile u16 *gInterruptMaskReg;
extern s32 g_intrTimeoutCnt;
extern char g_intrUnexpectedMsg[];
extern char g_intrTimeoutMsg[];
void returnFromException(void);
void biosPrintf(void *, ...);
/**
 * Main interrupt dispatcher: initializes the handler environment on first entry, then repeatedly takes
 * the pending-and-enabled interrupt mask and calls each handler after clearing its bit in I_STAT.
 * Interrupts that stay pending are counted and, after 0x800 passes, reported and cleared; the function
 * finally leaves the interrupt state and returns from the exception.
 */
void interruptDispatch(void) {
    int irq;
    u16 pending;
    if (gInterruptEnv.interruptsInitialized == 0) {
        biosPrintf(&g_intrUnexpectedMsg, *g_pIntStatusReg);
        returnFromException();
    }
    gInterruptEnv.inInterrupt = 1;
    while ((pending = (gInterruptEnv.enabledInterruptsMask & *g_pIntStatusReg) & *gInterruptMaskReg) != 0) {
        for (irq = 0; pending && irq < 11; ++irq, pending >>= 1) {
            if (pending & 1) {
                *g_pIntStatusReg = ~(1 << irq);
                if (gInterruptEnv.handlers[irq]) {
                    gInterruptEnv.handlers[irq]();
                }
            }
        }
    }
    if (*g_pIntStatusReg & *gInterruptMaskReg) {
        if (g_intrTimeoutCnt++ > 0x800) {
            biosPrintf(&g_intrTimeoutMsg, *g_pIntStatusReg, *gInterruptMaskReg);
            g_intrTimeoutCnt = 0;
            *g_pIntStatusReg = 0;
        }
    } else {
        g_intrTimeoutCnt = 0;
    }
    gInterruptEnv.inInterrupt = 0;
    returnFromException();
}
