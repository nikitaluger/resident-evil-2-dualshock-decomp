extern s32 gSceneEventPtr;

/** Starts scene event Evt_no on the SCE task pSce. It looks the event's offset
 * up in the SCD event table, marks the task running, points its command-data
 * pointer at the command block selected by the task's floor byte, clears the
 * two ids, and sets the command cursor to the event. */
void startSceneEvent(u8 *pSce, u32 Evt_no) {
    SceTaskHeadView *pTask;
    u8 *pScd;
    u32 D0;

    pTask = (SceTaskHeadView *)pSce;
    pScd = (u8 *)gSceneEventPtr;
    D0 = ((u16 *)pScd)[Evt_no];
    pTask->status = 1;
    pTask->state = 0;
    pTask->pCommandData = pSce + ((pTask->nFloor << 5) + 0xC0);
    pTask->id4 = -1;
    pTask->id8 = -1;
    pTask->pCmd = pScd + D0;
}
