void allocTexDisplayBuffers();
void func_80059438();
void func_800769C4();
void setPrimSemiTrans();
void func_8008FB34();
void func_80094870();
s32 CdRead();
s32 bgSetMode();
s32 func_80031F00();
s32 func_80031F6C();
s32 TaskSleep();
s32 setSoundOutputMode();
s32 Mapping_tim();
s32 func_8008D26C();
s32 func_80090304();
s32 func_8009609C();
extern char D_80010A08[];
extern char D_8009DBAC[];
extern char D_8009DBEC[];
extern s32 D_800CE318;
extern s8 D_800CE5E1;
extern s32 gSystemFlg;
extern s8 D_800CFB85;
extern s16 gTimVramXCursor;
extern char D_800DFAE0[];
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

    func_80059438();
    __repair_loop_constant = D_800DFAE0;
outerIdx = 0;
    func_8008D26C();
    func_800769C4(0, 0, 0x400, 0x200);
    func_80090304(1);
    bgSetMode(2, 0);
    primBase = D_800DFAE0;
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
        func_8008FB34(envPtr);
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
    func_80031F6C(1, &loadBackgroundWithFade);
    if (gBgLoadState[0] == 0) {
        do {
            TaskSleep(1);
        } while (gBgLoadState[0] == 0);
    }
    outerIdx = 0;
    allocTexDisplayBuffers();
    func_80094870(0);
    primTable = D_8009DBAC;
    do {
        innerIdx = 0;
        tableOffset = outerIdx << 5;
        primPtr2 = primTable;
loop_8:
        envPtr2 = (void *)tableOffset;
        envPtr2 += (s32)primPtr2;
        func_8008FB34(envPtr2);
        setPrimSemiTrans(envPtr2, 1);
        innerIdx += 1;
        primPtr2 += 0x10;
        if (innerIdx < 2) {
            goto loop_8;
        }
        envPtr2 = (void *)(outerIdx << 4);
        done = (s32)D_8009DBEC;
        envPtr2 += done;
        func_8008FB34(envPtr2);
        setPrimSemiTrans(envPtr2, 1);
        outerIdx += 1;
    } while (outerIdx < 2);
    CdRead(0xE1, 0x8011A000, 1, D_80010A08);
    gTimVramXCursor = 0x1C;
    Mapping_tim(0x8011A000);
    D_800CFB85 = 0;
    D_800CE5E1 = 0;
    setSoundOutputMode(0);
    func_8009609C(0, 1, 2);
    D_800CE318 = 0xD2706CA4;
    gSystemFlg |= 2;
    func_80031F00(0);
}
