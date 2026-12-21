/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSwapState;

/* Returns the current swap/display state (which display buffer mode the renderer is on); callers use it when choosing a display environment or reading the sequencer's tempo mode. */ s32 getVideoMode(void) {
    return gSwapState;
}
