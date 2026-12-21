s32 loadCdModule(s32, s32);
void TaskSleep(s32);
extern s32 gFreeWorkHead;
extern s16 Save_stage_no;

/**
 * Loads the current stage's overlay module from the CD into memory at 0x8011A000. The module's
 * 4-byte-aligned size is added to that base and the resulting end address is stored as the free work
 * buffer head, so room data can be allocated after the overlay; the task then sleeps one tick.
 */
void loadStageModule(void) {
    s32 size;
    s32 endAddr;
    s32 baseAddr;

    size = loadCdModule(2, Save_stage_no + 8);
    baseAddr = 0x8011A000;
    size = (size + 3) & ~3;
    endAddr = baseAddr + size; size = endAddr;
    gFreeWorkHead = size;
    TaskSleep(1);
}
