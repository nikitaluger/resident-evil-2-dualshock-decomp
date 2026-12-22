typedef struct {
    s32 Be_flg;
    u8 pad04[0x141];
    u8 Free0;
    u8 pad146[0x1F8 - 0x146];
} OB_MODEL;

typedef struct {
    u8 pad00[0x413C];
    OB_MODEL Ob_model[1];
} GLOBAL_T;

s32 isEventFlagSet(u8 *pFlg, u32 No);
void setFlagBit(s32 *pFlg, u32 No);
s32 Rnd(void);
u32 getRoomId(s16 Stage_no, s16 Room_no);

extern s32 gSceFlagBlocks;
extern s32 pStage4EventFlags;
extern s32 pEarlyStageEventFlags;
extern s32 pStage4ChanceFlags;
extern u8 gGame[];

/**
 * Processes one scene-object command: reads its payload, stores the object data pointer in the game's
 * object table (counting newly used slots), selects the event-flag set for the current stage, and
 * either sets a flag by a random rate or clears it. Depending on that flag it clears or initializes
 * the object model's behaviour/free flags. Always returns 1.
 */
s32 setupSceObjectFromData(void *sce) {
    register u32 scratch;
    register u32 flagNo;
    register u32 modelNo;
    register s32 *flagsA;
    register s32 *flagsB;
    register u32 rate;
    register u8 *cmd;
    register GLOBAL_T *game;
    s16 Svec[4];

    game = (GLOBAL_T *)gGame;
    cmd = *(u8 **)((u8 *)sce + 0x1C);

    flagNo = *(u16 *)(cmd + 0x12);
    modelNo = cmd[0x14];
    *(u8 **)((u8 *)sce + 0x1C) = cmd + 0x18;

    scratch = cmd[1];
    if (*(void **)((u8 *)game + 0x2370 + scratch * 4) == 0) {
        (*(u8 *)((u8 *)game + 0x8048))++;
    }
    *(void **)((u8 *)game + 0x2370 + scratch * 4) = cmd + 2;

    if (*(s16 *)((u8 *)game + 0x8634) >= 4) {
        flagsA = pStage4EventFlags;
        flagsB = pStage4ChanceFlags;
    } else {
        flagsA = gSceFlagBlocks;
        flagsB = pEarlyStageEventFlags;
    }

    if (!isEventFlagSet((u8 *)game + 0x8724, getRoomId(*(s16 *)((u8 *)game + 0x8634), *(s16 *)((u8 *)game + 0x8636)))) {
        rate = cmd[0x16];
        if ((u32)((Rnd() * 100) / 256) < rate) {
            setFlagBit(flagsB, flagNo);
        } else {
            setFlagBit(flagsA, flagNo);
        }
    }

    if (isEventFlagSet((u8 *)flagsA, flagNo)) {
        *(u8 *)(*(void **)((u8 *)game + 0x2370 + scratch * 4)) = 0;
        if (modelNo < 0x20) {
            game->Ob_model[modelNo].Be_flg = 0x80000000;
            game->Ob_model[modelNo].Free0 = 0;
        }
    } else if (modelNo < 0x20) {
        scratch = cmd[0x15];
        game->Ob_model[modelNo].Free0 = scratch;
        if (scratch & 2) {
            game->Ob_model[modelNo].Be_flg = 0x80000000;
        }
    }
    return 1;
}
