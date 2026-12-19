struct InterruptEnvironment {
    u16 interruptsInitialized;
    s16 inInterrupt;
    void (*handlers[11])(void);
    u16 enabledInterruptsMask;
};
extern struct InterruptEnvironment gInterruptEnv;
extern volatile u16 *gIntStatusPtr;
extern volatile u16 *gIntMaskPtr;
extern s32 gIntTimeoutCount;
extern char gStrUnexpectedInterrupt[];
extern char gStrIntrTimeout[];
void returnFromException(void);
void biosA0Printf(void *, ...);
/**
 * PSX interrupt dispatcher. It initializes the interrupt environment on first use, then repeatedly
 * services pending IRQs: for each pending bit it acknowledges the source in I_STAT and calls the
 * registered handler. A watchdog logs and clears interrupts that stay pending too long, and it returns
 * from the exception when done.
 */
void interruptDispatch(void) {
    int irqIndex;
    u16 pendingMask;
    if (gInterruptEnv.interruptsInitialized == 0) {
        biosA0Printf(&gStrUnexpectedInterrupt, *gIntStatusPtr);
        returnFromException();
    }
    gInterruptEnv.inInterrupt = 1;
    while ((pendingMask = (gInterruptEnv.enabledInterruptsMask & *gIntStatusPtr) & *gIntMaskPtr) != 0) {
        for (irqIndex = 0; pendingMask && irqIndex < 11; ++irqIndex, pendingMask >>= 1) {
            if (pendingMask & 1) {
                *gIntStatusPtr = ~(1 << irqIndex);
                if (gInterruptEnv.handlers[irqIndex]) {
                    gInterruptEnv.handlers[irqIndex]();
                }
            }
        }
    }
    if (*gIntStatusPtr & *gIntMaskPtr) {
        if (gIntTimeoutCount++ > 0x800) {
            biosA0Printf(&gStrIntrTimeout, *gIntStatusPtr, *gIntMaskPtr);
            gIntTimeoutCount = 0;
            *gIntStatusPtr = 0;
        }
    } else {
        gIntTimeoutCount = 0;
    }
    gInterruptEnv.inInterrupt = 0;
    returnFromException();
}
