/* identical to func_80033370 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gCdVolumeTarget;
void setCdVolumeValue(s32 arg0);

/**
 * Fades the CD audio volume out from the saved target level to silence, stepping down by two and
 * programming the CD drive volume at each step.
 */
void fadeOutCdVolume(void) {
    s32 vol;

    vol = gCdVolumeTarget;
    if (vol >= 2) {
        do {
            setCdVolumeValue(vol);
            vol -= 2;
        } while (vol >= 2);
    }
    setCdVolumeValue(0);
}
