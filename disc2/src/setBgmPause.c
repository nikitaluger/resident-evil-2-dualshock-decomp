s32 isSeqTrackPlaying(s16 arg0, s16 arg1);
void func_8007CABC(s16 arg0);
void func_8007CCB8(s16 arg0);
void func_8007EFD0(s16 arg0, s16 arg1, s16 arg2);
extern u8 gSeqCounter[];
extern u8 D_800D757C[];
extern u8 gBgmVolume;

/**
 * Pauses or resumes the BGM sequence channels. For each of the three channel
 * slots it flips between the active and paused states: on resume it restores
 * the channel volume (scaled by gBgmVolume) and restarts the note, on pause it
 * silences the note and stops the track once the note is no longer sounding.
 */
void setBgmPause(s32 resume) {
    s16 volume;
    s32 chanOfs;
    s32 activeState;
    s32 pausedState;
    char *pState;
    char *pNote;
    char *pChannels;

    pausedState = 5;
    activeState = 1;
    pChannels = (char *)gSeqCounter;
    pState = pChannels + 0x18;
    pNote = pChannels + 0x1A;
    chanOfs = 0x18;
    do {
        pState -= 8;
        pNote -= 8;
        chanOfs -= 8;
        if (resume != 0) {
            if (*(u8 *)pState == pausedState) {
                volume = (s16)((*(u16 *)(D_800D757C + chanOfs) * gBgmVolume) / 100);
                func_8007EFD0((s16) *(s8 *)pNote, volume, volume);
                func_8007CCB8((s16) *(s8 *)pNote);
                *(u8 *)pState = (u8)activeState;
            }
        } else if ((*(u8 *)pState == activeState) && ((isSeqTrackPlaying((s16) *(s8 *)pNote, 0) << 0x10) != 0)) {
            func_8007EFD0((s16) *(s8 *)pNote, 0, 0);
            func_8007CABC((s16) *(s8 *)pNote);
            *(u8 *)pState = (u8)pausedState;
        }
    } while (pState != (char *)gSeqCounter);
}
