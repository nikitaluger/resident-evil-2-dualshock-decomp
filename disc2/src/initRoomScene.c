/* identical to func_80053528 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void selectRoomEnemyVab(void);
void func_80052C78(void);
void resetRoomState(void);
void initGameWork(void);
void initSceneTask(s32 arg0, s32 arg1);
void refreshCcSpriteTextures(void);
void initPlayerParts(void);
void objTriggerEspEffects(void);
s32 stageRoomToIndex(s32 arg0, s32 arg1);
void runSceneTasks(void);
void setBitFlag(s32 arg0, u32 arg1);
void clearBitFlag(s32 arg0, u32 arg1);
s32 checkBitFlag(s32 arg0, u32 arg1);
void copyWords16(s32 arg0, s32 *arg1, s32 arg2);
extern u8 gSceneRoutineTable[];
extern void *gRoomWork;
extern s32 gSysFlag[];
extern s16 gStageNo;
extern s16 gRoomNo;
extern s32 gSceneCurrentTaskPtr;
extern s8 gSceneUpdateActive;

/**
 * Sets up the room's scene system during room load: copies the scene routine table into scratchpad,
 * seeds the room random value, resets scene work, starts the room's two scene tasks, then initializes
 * enemy sound banks, object models and the player's parts.
 */
void initRoomScene(void) {
    if (gSysFlag[0] & 0x01000000) {
        if (checkBitFlag((s32)&gSysFlag[0x1366], stageRoomToIndex(gStageNo, gRoomNo)) == 0) {
            setBitFlag((s32)&gSysFlag[0x1338], 0xFF);
        } else {
            clearBitFlag((s32)&gSysFlag[0x1338], 0xFF);
        }
    }
    copyWords16(0x1F800000, (s32 *)gSceneRoutineTable, 0x400);
    func_80052C78();
    resetRoomState();
    initGameWork();
    gSceneUpdateActive = 0;
    gSceneCurrentTaskPtr = *(s32 *)((u8 *)gRoomWork + 0x48);
    initSceneTask(0, 0);
    gSceneCurrentTaskPtr = *(s32 *)((u8 *)gRoomWork + 0x4C);
    initSceneTask(1, 0);
    runSceneTasks();
    selectRoomEnemyVab();
    refreshCcSpriteTextures();
    initPlayerParts();
    objTriggerEspEffects();
}
