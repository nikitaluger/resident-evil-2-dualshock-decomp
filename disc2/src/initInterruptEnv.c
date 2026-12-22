extern u16 gInterruptEnv[];
extern u8 D_800ABC3C[];
extern u8 *g_pIntrHandlerTable;
extern u16 *g_pIntStatusReg;
extern u16 *gInterruptMaskReg;
extern volatile s32 *gDmaControlReg;

void zeroWordArray(s32 *arg0, s32 arg1);
s32 func_800987EC(u16 *arg0);
void interruptDispatch(void);
void setupInterruptEnvEntry(s32 *arg0);
void *initVblankTick(void);
void *initDmaInterrupt(void);
void func_80095674(void *arg0);
void ExitCriticalSection(void);

/**
 * Initialises the interrupt environment on first use: masks interrupts,
 * programs the DMA control register, installs the interrupt handler table
 * and starts its queue, then returns the environment pointer. Returns 0 when
 * the environment is already initialised.
 */
void *initInterruptEnv(void) {
    u16 *intrEnv = gInterruptEnv;
    volatile u16 *intMask;
    u16 *intStatus;

    if (*intrEnv == 0) {
        intStatus = g_pIntStatusReg;
        intMask = gInterruptMaskReg;
        *intMask = 0;
        *intStatus = *intMask;
        *gDmaControlReg = 0x33333333;
        zeroWordArray((s32 *)intrEnv, 0x41A);
        if (func_800987EC(intrEnv + 0x1C) != 0) {
            interruptDispatch();
        }
        *(s32 *)D_800ABC3C = (s32)(D_800ABC3C + 0xFDC);
        setupInterruptEnvEntry((s32 *)(D_800ABC3C - 4));
        *(s16 *)(D_800ABC3C - 0x3C) = 1;
        *(s32 *)(g_pIntrHandlerTable + 0x14) = (s32)initVblankTick();
        *(s32 *)(g_pIntrHandlerTable + 4) = (s32)initDmaInterrupt();
        func_80095674(g_pIntrHandlerTable);
        ExitCriticalSection();
        return D_800ABC3C - 0x3C;
    }
    return 0;
}
