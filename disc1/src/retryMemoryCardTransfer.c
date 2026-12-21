void testSpuTransferEvents(void);
s32 biosTransferRequest(s32);
s32 waitSpuTransferStatus(void);

/**
 * Retries a memory card transfer on the given port up to 10 times: it first polls the transfer status,
 * then issues a transfer request and waits for it to finish, stopping as soon as the wait reports
 * status 0. Returns 2 when no request was ever accepted, otherwise the last wait status.
 */
s32 retryMemoryCardTransfer(s32 port) {
    s32 tries;
    s32 status;

    tries = 10;
    status = 2;
    testSpuTransferEvents();
    do {
        if (biosTransferRequest(port * 0x10) != 0) {
            status = waitSpuTransferStatus();
            if (status == 0) {
                break;
            }
        }
    } while (--tries != 0);
    return status;
}
