/* identical to func_800530EC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gSceneTaskCursor;

/**
 * Initializes a scene script task for an event by looking up its offset in the current script table
 * and setting the task's initial state and script pointer.
 */
void initSceneTaskEvent(u8 *task, u32 eventNo) {
    u8 *scriptBase;
    u32 eventOffset;

    scriptBase = (u8 *)gSceneTaskCursor;
    eventOffset = ((u16 *)scriptBase)[eventNo];
    task[1] = 1;
    task[0] = 0;
    *(s32 *)(task + 0x140) = (s32)(task + ((*(s8 *)(task + 2) << 5) + 0xC0));
    *(s8 *)(task + 4) = -1;
    *(s8 *)(task + 8) = -1;
    *(u8 **)(task + 0x1C) = scriptBase + eventOffset;
}
