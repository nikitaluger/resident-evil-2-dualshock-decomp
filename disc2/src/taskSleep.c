typedef struct {
    s16 Tcb_status;
    s16 Tcb_sleep_ctr;
    u8 pad04[0x4C];
    s32 pPc;
} TASK;

extern void *gCurrentTask;
extern s32 D_800C3A70;

void func_8009571C(s32 arg0);

void taskSleep(u32 Sleep_counter) {
    TASK *pCt;

    pCt = (TASK *)gCurrentTask;
    pCt->Tcb_sleep_ctr = (s16)Sleep_counter;
    pCt->Tcb_status = 1;
    task_store_ra(&D_800C3A70);
    pCt->pPc = D_800C3A70;
    func_8009571C(0xFF000000);
}
