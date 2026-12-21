/* identical to func_80081530 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 spuGetVoiceVolumeRaw(s16);

s32 func_800814E8(s16 arg0) {
    if ((u16)arg0 < 0x18) {
        spuGetVoiceVolumeRaw(arg0);
        return 0;
    }
    return -1;
}
