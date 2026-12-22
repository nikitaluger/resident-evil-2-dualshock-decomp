/* identical to func_80084E90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_svmMaxVoice;

/**
 * Sets the maximum number of sound voices the driver may use. Accepts 1 to 24 (0x18): stores the value
 * in g_svmMaxVoice and returns it. Returns 0xFF without changing it when the request is 0 or 25 or
 * more. Called from initSoundSystem.
 */
u32 setSvmMaxVoice(u8 maxVoice) {
    if (maxVoice >= 0x19 || maxVoice == 0) {
        return 0xFF;
    }
    g_svmMaxVoice = maxVoice;
    return maxVoice;
}
