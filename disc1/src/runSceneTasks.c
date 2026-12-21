extern s8 gSceneTaskMode;
extern s32 gSceneEventPtr;
extern u8 gSceneTasks[];
extern u32 (*gSceneOpcodeTable[])(u8 *arg0);

/**
 * Runs one frame of the scene/event interpreter over tasks 10-13. It switches to the high task pool,
 * then for each active task executes opcode handlers until the task yields, finishes, or pops a nested
 * block's return address.
 */
void runSceneTasks(void) {
    s32 ifelLevel;
    u32 opResult;
    u8 *pSce;
    u32 taskIdx;

    gSceneTaskMode = 1;
    gSceneEventPtr = 0x801A1008;
    for (taskIdx = 10; taskIdx < 0xE; taskIdx++) {
        pSce = gSceneTasks + taskIdx * 0x174;
        if (pSce[1] == 0) {
            continue;
        }
        while (1) {
            opResult = gSceneOpcodeTable[*(u8 *)*(u8 **)(pSce + 0x1C)](pSce);
            if (opResult == 1) {
                continue;
            }
            if (opResult == 2) {
                break;
            }
            if (((s8 *)(pSce + *(s8 *)(pSce + 2)))[4] < 0) {
                break;
            }
            opResult = (u32)*(u32 **)(pSce + 0x140);
            *(u32 **)(pSce + 0x140) = (u32 *)(opResult - 4);
            ifelLevel = *(s8 *)(pSce + 2);
            *(u8 **)(pSce + 0x1C) = (u8 *)**(u32 ***)(pSce + 0x140);
            ((s8 *)(pSce + ifelLevel))[4]--;
        }
    }
}
