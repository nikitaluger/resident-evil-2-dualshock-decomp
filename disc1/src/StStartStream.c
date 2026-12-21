/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 StStartFrame;
extern s32 StEndFrame;
extern s32 StWaitStartFrame;

/**
 * Initializes stream playback state by setting the wait-for-start flag, start frame, and end frame for
 * the STR stream reader.
 */
void StStartStream(s32 waitStartFlag, s32 startFrame, s32 endFrame) {
    StWaitStartFrame = waitStartFlag;
    StStartFrame = startFrame;
    StEndFrame = endFrame;
}
