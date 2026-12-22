/* identical to stopCdXaPlayback in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gGameStatusFlag[];
extern s8 gCdXaRtnNo;
void cdSetReadyCallback(s32 arg0);
s32 CdIssueCommand(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void setSpuCdExtReverbMix(s32 arg0, s32 arg1, s32 arg2);
void fadeCdVolume(s32 arg0);

/**
 * Stops CD/XA playback by clearing the ready callback, issuing a CD pause command, and resetting XA/CD
 * audio state and volume.
 */
void stopCdXaPlayback(void) {
    cdSetReadyCallback(0);
    while (CdIssueCommand(9, 0, 0, -1) == 0) {
    }
    gCdXaRtnNo = 0;
    (*(s32 *)((0 << 2) + (u8 *)gGameStatusFlag)) &= ~0x20;
    setSpuCdExtReverbMix(0, 0, 0);
    fadeCdVolume(0);
}
