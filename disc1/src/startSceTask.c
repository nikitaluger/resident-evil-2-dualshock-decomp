void startSceneEvent(u8 *arg0, s32 arg1);
extern u8 gSceneTasks[];
extern u8 gSceneTaskMode;

/**
 * Starts a scene task at the requested priority level. When the level is above the table's normal
 * range it scans the scene task table for a free slot, clears the task's 24-byte work area, and hands
 * the slot to startSceneEvent with the given event number.
 */
void startSceTask(u32 Task_level, u32 Evt_no) {
    s32 *workPtr;
    u32 count;
    u8 *taskBase;
    u8 *task;

    taskBase = (u8 *)gSceneTasks;

    if (gSceneTaskMode == 0) {
        if (Task_level >= 10) {
            Task_level = 2;
            task = taskBase + Task_level * 0x174;

            while (task[1] && Task_level != 9) {
                Task_level++;
                task += 0x174;

                if (Task_level >= 10) return;
            }
        }
    } else {
        if (Task_level >= 14) {
            Task_level = 10;
            task = taskBase + Task_level * 0x174;

            for (; task[1] && Task_level != 13; task += 0x174) {
                Task_level++;

                if (Task_level >= 14) return;
            }
        }
    }

    task = taskBase + Task_level * 0x174;
    task[2] = 0;
    workPtr = (s32 *)(task + 0x158);
    count = 6;
    do {
        *workPtr++ = 0;
    } while (--count);

    startSceneEvent(task, Evt_no);
}
