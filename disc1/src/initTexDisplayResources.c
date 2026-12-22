void allocTexDisplayBuffers();
void initSoundSystem();
void clearVramRect();
void setPrimSemiTrans();
void initSprtFlatPrim();
void mdecInit();
s32 CdRead();
s32 bgSetMode();
s32 loadCdModuleCurrentSlot();
s32 setCdAsyncSlotEntry();
s32 TaskSleep();
s32 setSoundOutputMode();
s32 Mapping_tim();
s32 enableCdInterrupt();
s32 SetDispMask();
s32 padSetCurrentMainMode();
extern char D_80010A08[];
extern char gFadeOverlayPrimTable[];
extern char gPauseTile[];
extern s32 gRndSeed;
extern s8 gSoundOutputMode;
extern s32 gSystemFlg;
extern s8 gTextureInitFlag;
extern s16 gTimVramXCursor;
extern char gBgWork[];
extern u8 gBgLoadState[];
extern s32 loadBackgroundWithFade;

/**
 * Initializes display/drawing environments and primitives, loads the TEX.TIM texture from CD, then
 * sets sound/output mode and enables the system display state.
 */
void initTexDisplayResources(void) {
char * __repair_loop_constant;

    char *envBase;
    char *primBase;
    char *primPtr;
    char *primPtr2;
    s32 done;
    s32 innerIdx;
    s32 rectOffset;
    s32 envOffset;
    s32 outerIdx;
    s32 rectBase;
    s32 envBaseOffset;
    void *envPtr;
    void *envPtr2;
    void *rectPtr;
    char *primTable;
    s32 tableOffset;

    initSoundSystem();
    __repair_loop_constant = gBgWork;
outerIdx = 0;
    enableCdInterrupt();
    clearVramRect(0, 0, 0x400, 0x200);
    SetDispMask(1);
    bgSetMode(2, 0);
    primBase = gBgWork;
    envBaseOffset = 0x13C;
    rectBase = 0;
    do {
        innerIdx = 0;
        envBase = __repair_loop_constant + envBaseOffset;
        primPtr = primBase;
        envOffset = 0xC;
        rectOffset = rectBase;
loop_2:
        envPtr = envBase + envOffset;
        rectPtr = __repair_loop_constant + rectOffset;
        *(s16 *)((s8 *)rectPtr + 0x150) = 0;
        *(s16 *)((s8 *)rectPtr + 0x154) = 0x140;
        *(s16 *)((s8 *)rectPtr + 0x152) = 0;
        *(s16 *)((s8 *)rectPtr + 0x156) = 0xF0;
        initSprtFlatPrim(envPtr);
        setPrimSemiTrans(envPtr, 1);
        *(s8 *)((s8 *)primPtr + 0x14C) = 0;
        *(s8 *)((s8 *)primPtr + 0x14D) = 0;
        *(s8 *)((s8 *)primPtr + 0x14E) = 0;
        primPtr += 0x10;
        envOffset += 0x10;
        innerIdx += 1;
        rectOffset += 0x10;
        done = (innerIdx < 2);
        if (done) {
            goto loop_2;
        }
        primBase += 0x4C;
        envBaseOffset += 0x4C;
        outerIdx += 1;
        rectBase += 0x4C;
    } while (outerIdx < 4);
    TaskSleep(1);
    gBgLoadState[0] = 0;
    setCdAsyncSlotEntry(1, &loadBackgroundWithFade);
    if (gBgLoadState[0] == 0) {
        do {
            TaskSleep(1);
        } while (gBgLoadState[0] == 0);
    }
    outerIdx = 0;
    allocTexDisplayBuffers();
    mdecInit(0);
    primTable = gFadeOverlayPrimTable;
    do {
        innerIdx = 0;
        tableOffset = outerIdx << 5;
        primPtr2 = primTable;
loop_8:
        envPtr2 = (void *)tableOffset;
        envPtr2 += (s32)primPtr2;
        initSprtFlatPrim(envPtr2);
        setPrimSemiTrans(envPtr2, 1);
        innerIdx += 1;
        primPtr2 += 0x10;
        if (innerIdx < 2) {
            goto loop_8;
        }
        envPtr2 = (void *)(outerIdx << 4);
        done = (s32)gPauseTile;
        envPtr2 += done;
        initSprtFlatPrim(envPtr2);
        setPrimSemiTrans(envPtr2, 1);
        outerIdx += 1;
    } while (outerIdx < 2);
    CdRead(0xE1, 0x8011A000, 1, D_80010A08);
    gTimVramXCursor = 0x1C;
    Mapping_tim(0x8011A000);
    gTextureInitFlag = 0;
    gSoundOutputMode = 0;
    setSoundOutputMode(0);
    padSetCurrentMainMode(0, 1, 2);
    gRndSeed = 0xD2706CA4;
    gSystemFlg |= 2;
    loadCdModuleCurrentSlot(0);
}
