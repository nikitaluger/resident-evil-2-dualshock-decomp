extern u8 gDsQueueCurrent[];
s32 CdSystemStatus(s32 arg0);
s32 dsCQIssue(u8 arg0, s32 arg1);

s32 DsCQStart(void) {
    s32 *idx_ptr;
    u8 *entry;

    if (CdSystemStatus(0) == 1) {
        idx_ptr = gDsQueueCurrent;
        entry = (u8 *)gDsQueueCurrent - 0xC4 + *idx_ptr * 0x18;
        if (*(s32 *)entry != 0) {
            return dsCQIssue(entry[4], *(s32 *)(entry + 0xC)) != 0;
        }
        return 0;
    }
    return 0;
}
