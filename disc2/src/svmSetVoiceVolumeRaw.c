/* identical to func_8008156C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_svmVoiceRegDirty[];
extern u8 g_svmVoiceRegBuf[];
extern u8 g_svmVoiceRightVol[];

/**
 * Sets an SPU voice channel's left and right volume registers in the SVM voice buffer without scaling
 * and marks the voice dirty. Returns 0 on success or -1 if the voice index is out of range (0-23).
 */
s16 svmSetVoiceVolumeRaw(s16 voice, s16 volLeft, s16 volRight) {
    if (voice >= 0 && voice < 0x18) {
        *(s16 *)((g_svmVoiceRegBuf + 0x2) + voice * 0x10) = volRight;
        *(s16 *)(g_svmVoiceRegBuf + voice * 0x10) = volLeft;
        g_svmVoiceRegDirty[voice] |= 3;
        return 0;
    }
    return -1;
}
