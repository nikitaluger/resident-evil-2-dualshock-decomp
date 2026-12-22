s32 getDsQueueCount(void); /* matched callee */
s32 CdSystemStatus(s32); /* matched callee */

/**
 * CD read status: returns CdSystemStatus(0) (cdMode) unless it equals 1 and the DS
 * command queue is busy, in which case it returns 2. Callers compare the result to 1.
 */
s32 cdGetReadStatus(void) {
    s32 cdCommandStatusCode;
    s32 result;

    cdCommandStatusCode = CdSystemStatus(0);
    result = cdCommandStatusCode;
    if (cdCommandStatusCode == 1) {
        result = cdCommandStatusCode;
        if (getDsQueueCount() > 0) {
            result = 2;
        }
    }
    return result;
}
