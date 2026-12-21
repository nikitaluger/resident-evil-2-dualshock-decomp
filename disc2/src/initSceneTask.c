/* identical to func_80053138 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void initSceneTaskEvent(u8 *arg0, s32 arg1);
extern u8 gSceneTaskTable[];
extern u8 gSceneUpdateActive;

/**
 * Finds a free scene task slot at or above the requested level (levels 2-9 normally, 10-13 while the
 * scene update is active), clears its work area and starts the given event on it.
 */
void initSceneTask(u32 taskLevel, u32 eventNo) {
    s32 *pClear;
    u32 clearCount;
    u8 *pTable;
    u8 *pTask;

    pTable = (u8 *)gSceneTaskTable;

    if (gSceneUpdateActive == 0) {
        if (taskLevel >= 10) {
            taskLevel = 2;
            pTask = pTable + taskLevel * 0x174;

            while (pTask[1] && taskLevel != 9) {
                taskLevel++;
                pTask += 0x174;

                if (taskLevel >= 10) return;
            }
        }
    } else {
        if (taskLevel >= 14) {
            taskLevel = 10;
            pTask = pTable + taskLevel * 0x174;

            for (; pTask[1] && taskLevel != 13; pTask += 0x174) {
                taskLevel++;

                if (taskLevel >= 14) return;
            }
        }
    }

    pTask = pTable + taskLevel * 0x174;
    pTask[2] = 0;
    pClear = (s32 *)(pTask + 0x158);
    clearCount = 6;
    do {
        *pClear++ = 0;
    } while (--clearCount);

    initSceneTaskEvent(pTask, eventNo);
}
