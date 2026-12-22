/* identical to func_80081688 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_svmVoiceRegDirty[];
extern u8 g_svmVoiceRegBuf[];
extern u8 g_svmVoiceRightVol[];

/* Sets an SPU voice's left and right volume in the SVM register buffer and marks the voice's registers dirty. Returns 0 on success, -1 if the voice index is out of range. */ s16 svmSetVoiceVolume(s16 voice, s16 volL, s16 volR) {
    s16 left;
    s16 right;

    if (voice >= 0 && voice < 0x18) {
        left = volL * 0x81;
        right = volR * 0x81;
        *(s16 *)((g_svmVoiceRegBuf + 0x2) + voice * 0x10) = right;
        *(s16 *)(g_svmVoiceRegBuf + voice * 0x10) = left;
        g_svmVoiceRegDirty[voice] |= 3;
        return 0;
    }
    return -1;
}
