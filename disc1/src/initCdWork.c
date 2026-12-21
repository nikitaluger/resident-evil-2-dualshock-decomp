extern u8 gCdWork[];
extern s32 gGameStatusFlags[];
extern u8 gCdSetModeParam;
s32 initDsSystem(void);
void setCdDebugLevel(s32 arg0);
void setDsEventHook(s32 arg0);
void setDsCommandHook(s32 arg0);
s32 dsCQEnqueue(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void setCdAudioMode(s32 arg0);

/**
 * Initialises the CD driver work area and DS command system, issues the initial CdlSetmode command,
 * and seeds default CD work state.
 */
void initCdWork(void) {
    u32 i;
    u8 *cdWork;

    cdWork = gCdWork;
    for (i = 12; i != 0;) {
        i--;
        (cdWork + i)[0x85C] = 0;
        *(u16 *)(cdWork + 0x868 + i * 2) = 0;
    }
    while (initDsSystem() == 0) {
    }
    gGameStatusFlags[0] &= ~0x20;
    setCdDebugLevel(0);
    setDsEventHook(0);
    setDsCommandHook(0);
    while (dsCQEnqueue(0xE, &gCdSetModeParam, 0, -1) == 0) {
    }
    cdWork[0] = 0;
    cdWork[1] = 0;
    cdWork[0x34] = 0;
    *(s32 *)(cdWork + 0x850) = 0x78;
    setCdAudioMode(1);
}
