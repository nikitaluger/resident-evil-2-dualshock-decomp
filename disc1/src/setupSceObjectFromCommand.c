s32 isEventFlagSet(s32 arg0, u32 arg1);
extern s32 gSceFlagBlocks;
extern s32 pStage4EventFlags;
extern u8 gGame[];
extern u8 nSceAot;
extern s16 Save_stage_no;

s32 setupSceObjectFromCommand(void *arg0) {
char __repair_stack_padding[8];
    s32 pFlagSet;
    s32 modelIdx;
    u16 flagNo;
    u8 temp_s1;
    u8 *gameBase;
    void *cmdData;
    void *temp_v0;
    void *temp_v1;

    cmdData = *(void **)((s8 *)arg0 + 0x1C);
    *(u8 *)((u8 *)cmdData + 3) |= 0x80;
    flagNo = *(u16 *)((s8 *)cmdData + 0x1A);
    modelIdx = *(u8 *)((s8 *)cmdData + 0x1C);
    *(void **)((s8 *)arg0 + 0x1C) = (s8 *)cmdData + 0x1E;
    temp_s1 = *(u8 *)((s8 *)cmdData + 1);
    gameBase = gGame;
    temp_v1 = (void *)((temp_s1 * 4) + gameBase);
    if (*(void **)((s8 *)temp_v1 + 0x2370) == NULL) {
        nSceAot += 1;
    }
    *(void **)((s8 *)temp_v1 + 0x2370) = (s8 *)cmdData + 2;
    if (Save_stage_no >= 4) {
        pFlagSet = pStage4EventFlags;
    } else {
        pFlagSet = gSceFlagBlocks;
    }
    if (isEventFlagSet(pFlagSet, flagNo) != 0) {
        *(s8 *)(*(void **)(((temp_s1 * 4) + gameBase) + 0x2370)) = 0;
        if (modelIdx < 0x20U) {
            temp_v0 = gameBase + (modelIdx * 0x1F8);
            *(s32 *)((s8 *)temp_v0 + 0x413C) = 0x80000000;
            *(s8 *)((s8 *)temp_v0 + 0x4281) = 0;
        }
    } else if (modelIdx < 0x20U) {
        temp_s1 = *(u8 *)((s8 *)cmdData + 0x1D);
        temp_v1 = gameBase + (modelIdx * 0x1F8);
        *(u8 *)((s8 *)temp_v1 + 0x4281) = temp_s1;
        if (temp_s1 & 2) {
            *(s32 *)((s8 *)temp_v1 + 0x413C) = 0x80000000;
        }
    }
    return 1;
}
