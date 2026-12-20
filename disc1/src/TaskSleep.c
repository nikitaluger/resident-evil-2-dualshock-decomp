typedef struct {
    s16 Tcb_status;
    s16 Tcb_sleep_ctr;
    u8 pad04[0x4C];
    s32 pPc;
} TASK;

extern void *gCurCdAsyncSlot;
extern s32 D_800C3AB8;

void func_80095764(s32 arg0);

void TaskSleep(u32 Sleep_counter) {
    TASK *pCt;

    pCt = (TASK *)gCurCdAsyncSlot;
    pCt->Tcb_sleep_ctr = (s16)Sleep_counter;
    pCt->Tcb_status = 1;
    task_store_ra(&D_800C3AB8);
    pCt->pPc = D_800C3AB8;
    func_80095764(0xFF000000);
}
