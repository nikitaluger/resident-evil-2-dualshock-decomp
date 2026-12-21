void testSpuEvents(void);
s32 waitSpuTransferComplete(void);
s32 retryMemoryCardTransfer(s32);
s32 cardInfo(s32);

/**
 * Polls the memory card in the given port (resetting its status first) until the card status is
 * stable, giving up after 8 tries. Returns 3 for an unusable card, 0 after re-initialising a card that
 * reported status 2, or the last status.
 */
s32 checkMemoryCard(s32 port) {
    s32 retries;
    s32 prevStatus;
    s32 cardStatus;

    retries = 8;
    prevStatus = 0xFF;
    testSpuEvents();
    do {
        if (cardInfo(port * 0x10) != 0) {
            cardStatus = waitSpuTransferComplete();
            if (cardStatus == 3) {
                return 3;
            }
            if (((cardStatus & 1) != 0) || (cardStatus != prevStatus)) {
                prevStatus = cardStatus;
            } else {
                break;
            }
        }
    } while (--retries != 0);
    if (cardStatus == 2) {
        retryMemoryCardTransfer(port);
        cardStatus = 0;
    }
    return cardStatus;
}
