/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gRcntChannelTable;

/* Clears RCNT channel control register; returns 1 when channel index < 3, else 0 */ s32 resetRcntChannel(s32 channelIndex) {
    s32 channel;

    channel = channelIndex & 0xFFFF;
    if (channel >= 3) {
        return 0;
    }
    *(s16 *)((channel * 0x10) + gRcntChannelTable) = 0;
    return 1;
}
