s32 isEventFlagSet(s32 arg0, u32 arg1);
extern s32 gSceFlagBlocks;
extern s32 pStage4EventFlags;
extern u8 gGame[];
extern u8 nSceAot;
extern s16 Save_stage_no;

/**
 * Handles one scene command: takes its payload from the scene entry, registers it in the SCE-AOT slot
 * table (counting newly used slots), and picks the event-flag block for the current stage. If the
 * command's flag is already set the AOT entry and its object model are disabled; otherwise the model's
 * free flags are stored and the model is marked busy when bit 1 is set. Always returns 1.
 */
s32 setupSceAotFromCommand(void *sce) {
char __repair_stack_padding[8];
    s32 pFlagBlock;
    s32 modelNo;
    u16 flagNo;
    u8 cmdByte;
    u8 *game;
    void *cmd;
    void *model;
    void *entry;

    cmd = *(void **)((s8 *)sce + 0x1C);
    flagNo = *(u16 *)((s8 *)cmd + 0x12);
    modelNo = *(u8 *)((s8 *)cmd + 0x14);
    *(void **)((s8 *)sce + 0x1C) = (s8 *)cmd + 0x16;
    cmdByte = *(u8 *)((s8 *)cmd + 1);
    game = gGame;
    entry = (void *)((cmdByte * 4) + game);
    if (*(void **)((s8 *)entry + 0x2370) == NULL) {
        nSceAot += 1;
    }
    *(void **)((s8 *)entry + 0x2370) = (s8 *)cmd + 2;
    if (Save_stage_no >= 4) {
        pFlagBlock = pStage4EventFlags;
    } else {
        pFlagBlock = gSceFlagBlocks;
    }
    if (isEventFlagSet(pFlagBlock, flagNo) != 0) {
        *(s8 *)(*(void **)(((cmdByte * 4) + game) + 0x2370)) = 0;
        if (modelNo < 0x20U) {
            model = game + (modelNo * 0x1F8);
            *(s32 *)((s8 *)model + 0x413C) = 0x80000000;
            *(s8 *)((s8 *)model + 0x4281) = 0;
        }
    } else if (modelNo < 0x20U) {
        cmdByte = *(u8 *)((s8 *)cmd + 0x15);
        entry = game + (modelNo * 0x1F8);
        *(u8 *)((s8 *)entry + 0x4281) = cmdByte;
        if (cmdByte & 2) {
            *(s32 *)((s8 *)entry + 0x413C) = 0x80000000;
        }
    }
    return 1;
}
