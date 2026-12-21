/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
void StStartStream(s32, s32, s32); /* matched callee */
extern s32 Stframe_no;
extern s16 Stsector_offset;
extern s32 StRgb24;
extern s32 StFunc1;
extern s32 StFunc2;
extern s32 StCHANNEL;
extern s32 CChannel;
extern s32 StEmu_Addr;

/**
 * Configures the CD stream player for movie playback: starts the stream over the given frame range,
 * stores the two stream callbacks, selects RGB24 output from bit 0 of mode, and resets the channel,
 * sector and frame counters. Called by startMovieStream before it issues the movie's CD read.
 */
void StSetStream(s32 mode, s32 startFrame, s32 endFrame, s32 func1, s32 func2) {
    StStartStream(1, startFrame, endFrame);
    StEmu_Addr = 0;
    StFunc1 = func1;
    StRgb24 = mode & 1;
    CChannel = 0;
    StCHANNEL = 0;
    Stsector_offset = 0;
    Stframe_no = 0;
    StFunc2 = func2;
}
