void releaseCdAsyncSlot(void);
extern void (*gDoorTransitionHandlers[])(void);
extern u8 gDoorTransitionState[];

/**
 * Runs the door-transition state machine: while a handler exists for the current state index it calls
 * the handler and advances the index, then finishes by releasing the pending CD async read.
 */
void runDoorTransitionTask(void) {
    u8 *p;
    u8 *idx;
    void (**table)(void);

    p = gDoorTransitionState;
    if (gDoorTransitionHandlers[*p] != 0) {
        idx = p;
        table = gDoorTransitionHandlers;
        do {
            table[*idx]();
            (*idx)++;
        } while (table[*idx] != 0);
    }
    releaseCdAsyncSlot();
}
