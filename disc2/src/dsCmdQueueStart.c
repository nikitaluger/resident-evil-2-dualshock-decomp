/* identical to func_80089DE0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 dsCmdIndex[];
s32 dsSystemStatus(s32 arg0);
s32 cdIssueQueuedCommand(u8 arg0, s32 arg1);

s32 dsCmdQueueStart(void) {
    s32 *idx_ptr;
    u8 *entry;

    if (dsSystemStatus(0) == 1) {
        idx_ptr = dsCmdIndex;
        entry = (u8 *)dsCmdIndex - 0xC4 + *idx_ptr * 0x18;
        if (*(s32 *)entry != 0) {
            return cdIssueQueuedCommand(entry[4], *(s32 *)(entry + 0xC)) != 0;
        }
        return 0;
    }
    return 0;
}
