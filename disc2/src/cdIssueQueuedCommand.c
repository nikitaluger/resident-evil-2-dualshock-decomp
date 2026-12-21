extern s32 g_cdState;
extern s32 D_800AD1F4[];
s32 issueCdCommand(s32 arg0, s32 arg1, s32 *arg2);

s32 cdIssueQueuedCommand(s32 arg0, s32 arg1) {
    if (D_800AD1F4[10] == 0) {
        if (D_800AD1F4[0] != 0) {
            if (g_cdState == 1) {
                D_800AD1F4[6] = 0x1F;
                g_cdState = 2;
                D_800AD1F4[8] = 0xB;
                return issueCdCommand(arg0 & 0xFF, arg1, &D_800AD1F4[10]);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
