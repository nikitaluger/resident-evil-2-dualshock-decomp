extern u8 gEspWorkEnd[];

/**
 * Walks the ESP effect work array and frees every active slot by zeroing its id, state and timer
 * fields. Empty slots (type 0) and persistent effects (type 5, subtypes 2 and 3) are left alone.
 * Called from dieDemoUpdate.
 */
void clearEspWorksExceptPersistent(void) {
    u8 *work;
    u8 *workEnd;
    s32 shouldClear;
    u8 workType;
    u8 subType;

    workEnd = gEspWorkEnd;
    work = workEnd - 0x2E80;
    do {
        work += 0x7C;
        workType = work[0x1C];
        shouldClear = 1;
        if (workType == 0) {
            shouldClear = 0;
        } else if (workType == 5) {
            subType = work[0x1E];
            if (subType == 2) {
                shouldClear = 0;
            }
            if (subType == 3) {
                shouldClear = 0;
            }
        }
        if (shouldClear != 0) {
            work[1] = 0;
            *work = 0;
            *(s16 *)(work + 0x18) = 0;
        }
    } while (work != workEnd);
}
