extern s32 gSpuTransferState;
extern s32 gSpuTransferEvent;
extern s32 gSpuTransferMode;
s32 spuTransferStatus(s32 chan);

/**
 * Returns the SPU transfer state used while loading VAB data: 1 when the
 * transfer is idle or has just completed, 0 while it is still busy. When
 * wait is non-zero it blocks until the transfer finishes; on completion it
 * latches the state flag and returns 1.
 */
s32 vabTransCompleted(s32 wait) {
    s32 constOne = 1;
    s32 status;

    if ((gSpuTransferMode == constOne) || (gSpuTransferState == constOne)) {
        return 1;
    }
    status = spuTransferStatus(gSpuTransferEvent);
    if (wait == constOne) {
        while (status == 0) {
            status = spuTransferStatus(gSpuTransferEvent);
        }
        status = 1;
        goto transferDone;
    }
    if (status == constOne) {
transferDone:
        gSpuTransferState = status;
    }
    return status;
}
