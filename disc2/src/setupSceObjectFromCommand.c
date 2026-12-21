/* identical to func_80055008 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 checkBitFlag(s32 arg0, u32 arg1);
extern s32 gStageBitFlags0;
extern s32 gStageBitFlags1;
extern u8 gGpuWork[];
extern u8 gSceRegisteredPartCount;
extern s16 gStageNo;

/**
 * Handles one SCE object command record: marks the record, advances the script cursor past it, and
 * publishes its payload in the per-object slot table (counting newly used slots). Then it either mutes
 * and frees the object model when the object's hide flag is set for this stage group, or copies the
 * record's flags into the model. Returns 1 to continue with the next script record.
 */
s32 setupSceObjectFromCommand(void *arg0) {
char __repair_stack_padding[8];
    s32 pHideFlags;
    s32 omNo;
    u16 flagNo;
    u8 work;
    u8 *pGame;
    void *pCmd;
    void *pModel;
    void *pSlot;

    pCmd = *(void **)((s8 *)arg0 + 0x1C);
    *(u8 *)((u8 *)pCmd + 3) |= 0x80;
    flagNo = *(u16 *)((s8 *)pCmd + 0x1A);
    omNo = *(u8 *)((s8 *)pCmd + 0x1C);
    *(void **)((s8 *)arg0 + 0x1C) = (s8 *)pCmd + 0x1E;
    work = *(u8 *)((s8 *)pCmd + 1);
    pGame = gGpuWork;
    pSlot = (void *)((work * 4) + pGame);
    if (*(void **)((s8 *)pSlot + 0x2370) == NULL) {
        gSceRegisteredPartCount += 1;
    }
    *(void **)((s8 *)pSlot + 0x2370) = (s8 *)pCmd + 2;
    if (gStageNo >= 4) {
        pHideFlags = gStageBitFlags1;
    } else {
        pHideFlags = gStageBitFlags0;
    }
    if (checkBitFlag(pHideFlags, flagNo) != 0) {
        *(s8 *)(*(void **)(((work * 4) + pGame) + 0x2370)) = 0;
        if (omNo < 0x20U) {
            pModel = pGame + (omNo * 0x1F8);
            *(s32 *)((s8 *)pModel + 0x413C) = 0x80000000;
            *(s8 *)((s8 *)pModel + 0x4281) = 0;
        }
    } else if (omNo < 0x20U) {
        work = *(u8 *)((s8 *)pCmd + 0x1D);
        pSlot = pGame + (omNo * 0x1F8);
        *(u8 *)((s8 *)pSlot + 0x4281) = work;
        if (work & 2) {
            *(s32 *)((s8 *)pSlot + 0x413C) = 0x80000000;
        }
    }
    return 1;
}
