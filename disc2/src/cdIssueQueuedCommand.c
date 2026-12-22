extern s32 g_cdState;
extern s32 gCdCommandQueue[];
s32 issueCdCommand(s32 arg0, s32 arg1, s32 *arg2);

/* Issues a queued CD command (0x1F) with parameter `param` when the queue is enabled, not busy, and the CD is in state 1; stores the result pointer in the queue's busy slot and returns issueCdCommand's result, otherwise returns 0. */ s32 cdIssueQueuedCommand(s32 arg0, s32 arg1) {
    if (gCdCommandQueue[10] == 0) {
        if (gCdCommandQueue[0] != 0) {
            if (g_cdState == 1) {
                gCdCommandQueue[6] = 0x1F;
                g_cdState = 2;
                gCdCommandQueue[8] = 0xB;
                return issueCdCommand(arg0 & 0xFF, arg1, &gCdCommandQueue[10]);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
