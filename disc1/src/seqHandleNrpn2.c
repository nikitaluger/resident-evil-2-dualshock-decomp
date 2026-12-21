extern s32 *gSeqChannelTable[];
s32 readSeqDeltaTime(s32, s16);
/**
 * Handles controller events for one sequencer channel. Controller 0x14 latches a
 * parameter and restores the read pointer from the event start, 0x1E counts down
 * the parameter's remaining bytes (re-arming when it runs out), and any other
 * controller just bumps the controller-event counter. Every path finishes by
 * reading the next delta time from the sequence stream.
 */
void seqHandleNrpn2(s16 seqIndex, s16 channelIndex, u8 controller) {
    SeqChannel *chan;
    u8 remaining;
    u32 count;

    chan = (SeqChannel *)((u8 *)gSeqChannelTable[seqIndex] + (channelIndex * 0xB0));
    switch (controller) {
        case 0x14:
            chan->lastController = controller;
            chan->paramLatch = 1;
            chan->deltaTime = readSeqDeltaTime(seqIndex, channelIndex);
            chan->nextPtr = chan->readPtr;
            return;
        case 0x1E:
            remaining = chan->paramCount;
            count = remaining & 0xFF;
            chan->lastController = controller;
            if (count == 0) {
                chan->paramStored = 0;
                chan->deltaTime = readSeqDeltaTime(seqIndex, channelIndex);
                return;
            }
            if (count < 0x7FU) {
                chan->paramCount = remaining - 1;
                chan->deltaTime = readSeqDeltaTime(seqIndex, channelIndex);
                if (chan->paramCount != 0) {
                    chan->readPtr = chan->nextPtr;
                    return;
                }
                chan->paramStored = 0;
                return;
            }
            readSeqDeltaTime(seqIndex, channelIndex);
            chan->deltaTime = 0;
            chan->readPtr = chan->nextPtr;
            return;
        default:
            chan->lastController = controller;
            chan->ctrlEventCount = chan->ctrlEventCount + 1;
            chan->deltaTime = readSeqDeltaTime(seqIndex, channelIndex);
            return;
    }
}
