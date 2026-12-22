extern u16 gInterruptEnv[];
extern u8 gInterruptEnvFrame[];
extern u8 *pIntrEnv;
extern u16 *gIntStatusPtr;
extern u16 *gIntMaskPtr;
extern volatile s32 *pDmaDpcr;

void clearInterruptEnv(s32 *arg0, s32 arg1);
s32 biosSetJmp(u16 *arg0);
void interruptDispatch(void);
void HookEntryInt(s32 *arg0);
void *initVsync(void);
void *initDmaInterrupt(void);
void func_800956BC(void *arg0);
void ExitCriticalSection(void);

/**
 * Initializes the interrupt environment on first use: clears IRQ mask/status, resets DMA control,
 * zeroes the interrupt table, hooks the exception entry point, installs VSync and DMA handlers, and
 * returns the exception stack frame pointer (or NULL if already initialized).
 */
void *initInterruptEnv(void) {
    u16 *env = gInterruptEnv;
    volatile u16 *pMask;
    u16 *pStatus;

    if (*env == 0) {
        pStatus = gIntStatusPtr;
        pMask = gIntMaskPtr;
        *pMask = 0;
        *pStatus = *pMask;
        *pDmaDpcr = 0x33333333;
        clearInterruptEnv((s32 *)env, 0x41A);
        if (biosSetJmp(env + 0x1C) != 0) {
            interruptDispatch();
        }
        *(s32 *)gInterruptEnvFrame = (s32)(gInterruptEnvFrame + 0xFDC);
        HookEntryInt((s32 *)(gInterruptEnvFrame - 4));
        *(s16 *)(gInterruptEnvFrame - 0x3C) = 1;
        *(s32 *)(pIntrEnv + 0x14) = (s32)initVsync();
        *(s32 *)(pIntrEnv + 4) = (s32)initDmaInterrupt();
        func_800956BC(pIntrEnv);
        ExitCriticalSection();
        return gInterruptEnvFrame - 0x3C;
    }
    return 0;
}
