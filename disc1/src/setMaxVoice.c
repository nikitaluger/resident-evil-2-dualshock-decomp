extern u8 gSvMaxVoice;

/**
 * Sets the maximum number of SPU voices the sound driver may use, storing it in gSvMaxVoice. Requests
 * of zero or 0x19 and above are rejected and return 0xFF; a valid request returns the value it stored.
 */
u32 setMaxVoice(u8 maxVoice) {
    if (maxVoice >= 0x19 || maxVoice == 0) {
        return 0xFF;
    }
    gSvMaxVoice = maxVoice;
    return maxVoice;
}
