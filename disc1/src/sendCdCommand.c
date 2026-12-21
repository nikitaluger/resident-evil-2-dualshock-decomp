/* identical to dsCQExecSync (matched), with its names changed by decompdecomp */
s32 dsCQEnqueue(s32, s32, s32, s32);
s32 dsCQGetResult(s32, s32);

/**
 * Sends a CD command and waits for it: enqueues the command type (arg0 low byte) with the given name,
 * polls dsCQGetResult until a status is available and copies the result block into arg2. Returns 1
 * when the final status is 2 (success), otherwise 0. Used by the movie playback setup.
 */
s32 sendCdCommand(s32 cmdType, s32 name, s32 resultBlock) {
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
