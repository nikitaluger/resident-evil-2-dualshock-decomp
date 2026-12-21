extern u8 gCdCmdResult[];
extern u8 gCdCmdResultCode;
extern u8 gCdDataResult[];
extern u8 gCdDataResultCode;
extern void cdReadyWait(s32);
extern void cdResultCopy(s32, u8 *);

/**
 * Waits for the CD drive to become ready, then collects one completed result: if the data result is
 * pending it clears its status word, copies the 8-byte payload to the caller's buffer and returns the
 * data result code; otherwise it does the same for the command result. Returns 0 when no result is
 * pending.
 */
u8 cdGetResult(s32 arg0) {
    s32 resultKind;
    u8 var_v0;

    cdReadyWait(0);
    if (*(s32 *)gCdDataResult == 1)
    {
      resultKind = 4;
    }
    else
    {
        resultKind = *(s32 *)gCdCmdResult == 1;
    }
    if (resultKind == 4)
    {
        *(s32 *)gCdDataResult = 0;
        cdResultCopy(arg0, gCdDataResult + 5);
        return gCdDataResultCode;
    }
    if (resultKind == 1)
    {
        *(s32 *)gCdCmdResult = 0;
        cdResultCopy(arg0, gCdCmdResult + 5);
        return gCdCmdResultCode;
    }
    return 0;
}
