/** Runs the door-opening demo: calls each non-NULL callback in
 *  doorDemoCallbacks in order until the table's NULL terminator. */
extern void (*doorDemoCallbacks[])(void);

void runDoorDemoSequence(void) {
    void (**callbackEntry)(void);
    void (*callback)(void);

    if (doorDemoCallbacks[0] != NULL) {
        callbackEntry = doorDemoCallbacks;
        do {
            callback = *callbackEntry;
            callbackEntry++;
            callback();
        } while (*callbackEntry != NULL);
    }
}
