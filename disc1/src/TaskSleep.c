typedef struct {
    s16 Tcb_status;
    s16 Tcb_sleep_ctr;
    u8 pad04[0x4C];
    s32 pPc;
} TASK;

extern void *gCurCdAsyncSlot;
extern s32 gTaskSavedPc;

void changeThread(s32 arg0);

/**
 * Suspends the current task: records the requested sleep count and a sleeping status in its control
 * block, saves the return address as the task's resume PC, and yields the CPU to another thread.
 */
void TaskSleep(u32 sleepCounter) {
    TASK *pTcb;

    pTcb = (TASK *)gCurCdAsyncSlot;
    pTcb->Tcb_sleep_ctr = (s16)sleepCounter;
    pTcb->Tcb_status = 1;
    task_store_ra(&gTaskSavedPc);
    pTcb->pPc = gTaskSavedPc;
    changeThread(0xFF000000);
}
