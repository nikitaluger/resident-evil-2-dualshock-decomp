s32 dsCQEnqueue(s32, s32, s32, s32);
s32 dsCQGetResult(s32, s32);

/**
 * Runs one CD command synchronously: enqueues the command type (arg0 low byte) with the given name,
 * then polls dsCQGetResult until a status arrives, copying the result block into arg2. Returns 1 when
 * the final status is 2 (success), otherwise 0.
 */
s32 dsCQExecSync(s32 cmdType, s32 name, s32 resultBlock) {
    s32 status;
    s32 handle;

    handle = dsCQEnqueue(cmdType & 0xFF, name, 0, 0);
    if (handle == 0) {
        return 0;
    }
    do {
        status = dsCQGetResult(handle, resultBlock) & 0xFF;
    } while (status == 0);
    return status == 2;
}
