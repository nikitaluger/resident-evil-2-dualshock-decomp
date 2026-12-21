/* identical to func_800335C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void taskExit(void);
extern void (*gDoorStepTable[])(void);
extern u8 gDoorStepIndex[];

/**
 * Runs door transition step functions in sequence using gDoorStepIndex, advancing through
 * gDoorStepTable until a null entry, then exits the task.
 */
void runDoorTransitionStepTask(void) {
    u8 *p;
    u8 *idx;
    void (**table)(void);

    p = gDoorStepIndex;
    if (gDoorStepTable[*p] != 0) {
        idx = p;
        table = gDoorStepTable;
        do {
            table[*idx]();
            (*idx)++;
        } while (table[*idx] != 0);
    }
    taskExit();
}
