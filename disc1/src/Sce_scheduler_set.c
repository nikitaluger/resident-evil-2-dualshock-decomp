void selectEnemyVab(void);
void updateRandom(void);
void resetRoomState(void);
void initRoomRuntime(void);
void startSceTask(s32 taskLevel, s32 evtNo);
void setupModelColors(void);
void setupPlayerParts(void);
void setupRoomObjectEsp(void);
s32 getRoomId(s32 stageNo, s32 roomNo);
void execSceTasks(void);
void setFlagBit(s32 arg0, u32 arg1);
void clearFlagBit(s32 arg0, u32 arg1);
s32 isEventFlagSet(s32 arg0, u32 arg1);
void copyMem16(s32 arg0, s32 *arg1, s32 arg2);
extern u8 gSceneOpcodeTable[];
extern void *gCurrentRoom;
extern s32 gSystemFlg[];
extern s16 Save_stage_no;
extern s16 Room_no;
extern s32 gSceneEventPtr;
extern s8 gSceneTaskMode;

/**
 * Sets up the room's script scheduler (the SCD virtual machine) during Room_set.
 * Updates the room flag byte for the current stage/room when system flag
 * 0x01000000 is set, copies the SCD opcode handler table to scratchpad, advances
 * the random seed, resets and initialises room runtime state, starts the two room
 * event scripts (ROOM_WORK.pScdx and .pScd) as tasks 0 and 1, runs them, then
 * selects the enemy VAB and sets up model colours, player parts and room object
 * ESP effects.
 */
void Sce_scheduler_set(void) {
    if (gSystemFlg[0] & 0x01000000) {
        /* one flag byte per room, keyed by the room's event-flag bit */
        if (isEventFlagSet((s32)&gSystemFlg[0x1366], getRoomId(Save_stage_no, Room_no)) == 0) {
            setFlagBit((s32)&gSystemFlg[0x1338], 0xFF);
        } else {
            clearFlagBit((s32)&gSystemFlg[0x1338], 0xFF);
        }
    }
    /* copy the 256-entry SCD opcode handler table to scratchpad */
    copyMem16(0x1F800000, (s32 *)gSceneOpcodeTable, 0x400);
    updateRandom();
    resetRoomState();
    initRoomRuntime();
    gSceneTaskMode = 0;
    /* task 0 runs the script at pScdx (ROOM_WORK 0x48), task 1 the script at pScd (0x4C) */
    gSceneEventPtr = *(s32 *)((u8 *)gCurrentRoom + 0x48);
    startSceTask(0, 0);
    gSceneEventPtr = *(s32 *)((u8 *)gCurrentRoom + 0x4C);
    startSceTask(1, 0);
    execSceTasks();
    selectEnemyVab();
    setupModelColors();
    setupPlayerParts();
    setupRoomObjectEsp();
}
