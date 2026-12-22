/* identical to func_8003331C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void setCdVolumeValue(s32 arg0);
extern u16 gCdVolumeTarget;

/**
 * Ramps the CD audio volume from 0 up to the configured target level.
 */
void rampCdVolumeToTarget(void) {
    s32 i;

    for (i = 0; i <= gCdVolumeTarget; i++) {
        setCdVolumeValue(i);
    }
}
