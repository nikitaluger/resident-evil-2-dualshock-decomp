/* identical to func_80079FF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void ssVmSetVolRamp(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
s16 ssGetSeqVol(s16 arg0, u16 *arg1, u16 *arg2);
extern char gSeqTrackWork[];

/**
 * Sets a sequence track's volume: clamps the requested volume to the track's left/right limits,
 * applies it together with the pan value to the track work, and marks the volume as changed in the
 * track flags. Companion to ssGetSeqVol.
 */
void setSeqTrackVolume(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    u16 volL;
    u16 volR;
    s16 var_s2;

    var_s2 = arg2;
    ssGetSeqVol((s16)(arg0 | (arg1 << 8)), &volL, &volR);
    if (volL < arg2) {
        var_s2 = volL;
    } else if (volR < arg2) {
        var_s2 = volR;
    }
    ssVmSetVolRamp(arg0, arg1, var_s2, arg3);
    *(s32 *)(*(u8 **)((char *)gSeqTrackWork + arg0 * 4) + arg1 * 0xB0 + 0x98) |= 0x20;
    *(s32 *)(*(u8 **)((char *)gSeqTrackWork + arg0 * 4) + arg1 * 0xB0 + 0x98) &= ~0x10;
}
