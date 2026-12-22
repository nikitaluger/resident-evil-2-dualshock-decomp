/* identical to func_80054E14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 checkBitFlag(u8 *pFlg, u32 No);
void setBitFlag(s32 *pFlg, u32 No);
s32 randByte(void);
u32 stageRoomToIndex(s16 Stage_no, s16 Room_no);

extern s32 gStageBitFlags0;
extern s32 gStageBitFlags1;
extern s32 gSceSpawnBitFlags0;
extern s32 gSceSpawnFlagTbl;
extern u8 gGpuWork[];

/**
 * Handles one SCE object-setup record: advances the script cursor, stores the record's data pointer in
 * the per-object slot table (counting newly loaded slots), then decides whether the object model
 * should load. On a room's first visit it sets either the spawn or the hide flag for this object at
 * random using the record's rate; the hide flag frees the slot and model, otherwise the record's flags
 * are copied into the model. Returns 1 to continue with the next script record.
 */
s32 setupSceObjectFromData(void *pSce) {
    register u32 work;
    register u32 flagNo;
    register u32 omNo;
    register s32 *hideFlags;
    register s32 *spawnFlags;
    register u32 rate;
    register u8 *pData;
    register GLOBAL_T *pGame;
    s16 Svec[4];

    pGame = (GLOBAL_T *)gGpuWork;
    pData = *(u8 **)((u8 *)pSce + 0x1C);

    flagNo = *(u16 *)(pData + 0x12);
    omNo = pData[0x14];
    *(u8 **)((u8 *)pSce + 0x1C) = pData + 0x18;

    work = pData[1];
    if (*(void **)((u8 *)pGame + 0x2370 + work * 4) == 0) {
        (*(u8 *)((u8 *)pGame + 0x8048))++;
    }
    *(void **)((u8 *)pGame + 0x2370 + work * 4) = pData + 2;

    if (*(s16 *)((u8 *)pGame + 0x8634) >= 4) {
        hideFlags = gStageBitFlags1;
        spawnFlags = gSceSpawnFlagTbl;
    } else {
        hideFlags = gStageBitFlags0;
        spawnFlags = gSceSpawnBitFlags0;
    }

    if (!checkBitFlag((u8 *)pGame + 0x8724, stageRoomToIndex(*(s16 *)((u8 *)pGame + 0x8634), *(s16 *)((u8 *)pGame + 0x8636)))) {
        rate = pData[0x16];
        if ((u32)((randByte() * 100) / 256) < rate) {
            setBitFlag(spawnFlags, flagNo);
        } else {
            setBitFlag(hideFlags, flagNo);
        }
    }

    if (checkBitFlag((u8 *)hideFlags, flagNo)) {
        *(u8 *)(*(void **)((u8 *)pGame + 0x2370 + work * 4)) = 0;
        if (omNo < 0x20) {
            pGame->Ob_model[omNo].Be_flg = 0x80000000;
            pGame->Ob_model[omNo].Free0 = 0;
        }
    } else if (omNo < 0x20) {
        work = pData[0x15];
        pGame->Ob_model[omNo].Free0 = work;
        if (work & 2) {
            pGame->Ob_model[omNo].Be_flg = 0x80000000;
        }
    }
    return 1;
}
