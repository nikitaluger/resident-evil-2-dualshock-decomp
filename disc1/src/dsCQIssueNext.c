extern s32 gDsQueueCurrent;
extern u8 gDsQueueCount[];
s32 CdSystemStatus(s32 arg0);
void dsCQIssue(u8 arg0, s32 arg1);

void dsCQIssueNext(void) {
    s32 temp_v0;
    register s32 *count_ptr;
    s32 *temp_v1;

    temp_v0 = CdSystemStatus(0);
    if (temp_v0 == 1) {
        count_ptr = gDsQueueCount;
        if ((*count_ptr > 0) && (CdSystemStatus(0) == temp_v0)) {
            temp_v1 = (s32 *)((u8 *)gDsQueueCount - 0xC8 + gDsQueueCurrent * 0x18);
            if (*temp_v1 != 0) {
                dsCQIssue(*(u8 *)((u8 *)temp_v1 + 4), *(s32 *)((u8 *)temp_v1 + 0xC));
            }
        }
    }
}
