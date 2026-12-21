/* identical to runSceneTaskUpdates in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s8 gSceneUpdateActive;
extern s32 gSceneCurrentTaskPtr;
extern u8 gSceneTaskTable[];
extern u32 (*gSceneRoutineTable[])(u8 *arg0);

/* Iterates the scene task table (entries 10-0xE), dispatching each active task through the routine function table and managing its countdown pointer until done. */ void runSceneTaskUpdates(void) {
    s32 frameOffset;
    u32 opResult;
    u8 *task;
    u32 taskIdx;

    gSceneUpdateActive = 1;
    gSceneCurrentTaskPtr = 0x801A1008;
    for (taskIdx = 10; taskIdx < 0xE; taskIdx++) {
        task = gSceneTaskTable + taskIdx * 0x174;
        if (task[1] == 0) {
            continue;
        }
        while (1) {
            opResult = gSceneRoutineTable[*(u8 *)*(u8 **)(task + 0x1C)](task);
            if (opResult == 1) {
                continue;
            }
            if (opResult == 2) {
                break;
            }
            if (((s8 *)(task + *(s8 *)(task + 2)))[4] < 0) {
                break;
            }
            opResult = (u32)*(u32 **)(task + 0x140);
            *(u32 **)(task + 0x140) = (u32 *)(opResult - 4);
            frameOffset = *(s8 *)(task + 2);
            *(u8 **)(task + 0x1C) = (u8 *)**(u32 ***)(task + 0x140);
            ((s8 *)(task + frameOffset))[4]--;
        }
    }
}
