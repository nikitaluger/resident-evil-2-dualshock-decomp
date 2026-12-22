extern void *gCurrentTask;
extern s32 gTaskResumePc;

void switchToKernel(s32 arg0);

/* Suspends the calling task (the current gCurrentTask slot) for Sleep_counter
 * frames: it stores the delay and status 1 in the task control block, saves its
 * own resume PC and switches back to the scheduler kernel. */
void taskSleep(u32 Sleep_counter) {
    TaskControl *pCt;

    pCt = (TaskControl *)gCurrentTask;
    pCt->sleepTime = (s16)Sleep_counter;
    pCt->status = 1;
    task_store_ra(&gTaskResumePc);
    pCt->resumePc = gTaskResumePc;
    switchToKernel(0xFF000000);
}
