s32 padTakeTransferResult(void);

/**
 * Thin wrapper that returns the pad transfer result from padTakeTransferResult (read-and-clear
 * status).
 */
s32 padTakeTransferResultWrapper(void) {
    return padTakeTransferResult();
}
