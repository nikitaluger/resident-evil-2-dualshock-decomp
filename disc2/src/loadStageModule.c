/* identical to func_8004A3C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 loadCdTask(s32, s32);
void taskSleep(s32);
extern s32 pFreeWorkHead;
extern s16 gStageNo;

/**
 * Loads the module for the current stage (CD load-table record stage+8), rounds the loaded size to a
 * word and sets the free-work head just past the module in the 0x8011A000 work area, then yields once.
 */
void loadStageModule(void) {
    s32 size;
    s32 end;
    s32 base;

    size = loadCdTask(2, gStageNo + 8);
    base = 0x8011A000;
    size = (size + 3) & ~3;
    end = base + size; size = end;
    pFreeWorkHead = size;
    taskSleep(1);
}
