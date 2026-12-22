extern s32 gPadTransferStatus;
extern void (*gPadTransferCallback)(s32);
extern s32 gPadMultitapFlag;
extern s32 gPadTransferWaitTicks;

s32 func_80096A24(void *, s32);

/**
 * One step of the low-level pad transfer state machine: when the pad callback hook is enabled it is
 * invoked for the send and receive buffers, then the hardware transfer runs with a timeout and its
 * response is interpreted. A zero response nibble is an error (-9); otherwise the nibble sets the next
 * wait time (minimum 0x20).
 */
s32 padTransferCheckResult(u8 *port) {
    s32 ret;
    s32 wait;

    if (gPadTransferStatus != 0) {
        gPadTransferCallback(*(s32 *)(port + 0xC) + 0x1E0);
        gPadTransferCallback(*(s32 *)(port + 0xC) + 0x2D0);
    }
    wait = 0;
    if (port[0x36] == 0) {
        wait = gPadMultitapFlag;
    }
    ret = func_80096A24(port, wait);
    if (ret < 0) {
        return ret;
    }
    if ((ret & 0xF0) == 0) {
        return -9;
    }
    if ((gPadTransferWaitTicks = (ret & 0xF) * 2) == 0) {
        gPadTransferWaitTicks = 0x20;
    }
    return 0;
}
