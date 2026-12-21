extern s32 gDsPrevEventHook;
extern u8 gDsEventHookInit[];
extern void setDsEventHook(s32);
extern void dsCQEnqueue(s32, s32, s32, s32);

/**
 * Restores the CD event hook saved earlier and queues a follow-up CD command (type 9, no retry) when
 * the event hook is marked initialized, then clears that flag. Called when CD event handling is torn
 * down (queue init, event handling, read finish).
 */
void dsRestoreEventHook(void) {
    s32 *hookState = gDsEventHookInit;

    if (*hookState == 1) {
        setDsEventHook(gDsPrevEventHook);
        dsCQEnqueue(9, 0, 0, -1);
    }
    *hookState = 0;
}
