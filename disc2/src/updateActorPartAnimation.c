/* identical to func_80054CD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 checkBitFlag(s32 arg0, u32 arg1);
extern s32 gStageBitFlags0;
extern s32 gStageBitFlags1;
extern u8 gGpuWork[];
extern u8 gSceRegisteredPartCount;
extern s16 gStageNo;

/** Walks an actor's part list, linking each part into a per-slot game-work entry and
 * setting or clearing per-frame animation flags based on a stage-specific bit flag. */
s32 updateActorPartAnimation(void *arg0) {
char __repair_stack_padding[8];
    s32 flagTable;
    s32 frameIdx;
    u16 partFlag;
    u8 slot;
    u8 *gameWork;
    void *part;
    void *frameEntry;
    void *slotEntry;

    part = *(void **)((s8 *)arg0 + 0x1C);
    partFlag = *(u16 *)((s8 *)part + 0x12);
    frameIdx = *(u8 *)((s8 *)part + 0x14);
    *(void **)((s8 *)arg0 + 0x1C) = (s8 *)part + 0x16;
    slot = *(u8 *)((s8 *)part + 1);
    gameWork = gGpuWork;
    slotEntry = (void *)((slot * 4) + gameWork);
    if (*(void **)((s8 *)slotEntry + 0x2370) == NULL) {
        gSceRegisteredPartCount += 1;
    }
    *(void **)((s8 *)slotEntry + 0x2370) = (s8 *)part + 2;
    if (gStageNo >= 4) {
        flagTable = gStageBitFlags1;
    } else {
        flagTable = gStageBitFlags0;
    }
    if (checkBitFlag(flagTable, partFlag) != 0) {
        *(s8 *)(*(void **)(((slot * 4) + gameWork) + 0x2370)) = 0;
        if (frameIdx < 0x20U) {
            frameEntry = gameWork + (frameIdx * 0x1F8);
            *(s32 *)((s8 *)frameEntry + 0x413C) = 0x80000000;
            *(s8 *)((s8 *)frameEntry + 0x4281) = 0;
        }
    } else if (frameIdx < 0x20U) {
        slot = *(u8 *)((s8 *)part + 0x15);
        slotEntry = gameWork + (frameIdx * 0x1F8);
        *(u8 *)((s8 *)slotEntry + 0x4281) = slot;
        if (slot & 2) {
            *(s32 *)((s8 *)slotEntry + 0x413C) = 0x80000000;
        }
    }
    return 1;
}
