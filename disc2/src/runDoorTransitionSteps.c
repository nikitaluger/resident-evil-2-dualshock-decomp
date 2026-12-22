extern void (*gDoorTransitionStepFuncs[])(void);

/**
 * Runs the door-transition step callbacks in order until the NULL terminator, as a subtask started by runDoorTransition.
 */
void runDoorTransitionSteps(void) {
    void (**step)(void);
    void (*stepFunc)(void);

    if (gDoorTransitionStepFuncs[0] != NULL) {
        step = gDoorTransitionStepFuncs;
        do {
            stepFunc = *step;
            step++;
            stepFunc();
        } while (*step != NULL);
    }
}
