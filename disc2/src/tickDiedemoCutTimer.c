typedef struct {
    char pad0[0x1B6];
    u16 phase;        /* 0x1B6 */
    char pad1B8[0x34];
    u16 timer;        /* 0x1EC */
} DiedemoCameraTimerWork;
extern DiedemoCameraTimerWork gDiedemoCamera;

/**
 * Counts down the diedemo cut timer and advances the cut phase when it expires.
 */
void tickDiedemoCutTimer(void) {
    u16 timer;

    timer = gDiedemoCamera.timer - 1;
    gDiedemoCamera.timer = timer;
    if ((s16) timer < 0) {
        gDiedemoCamera.phase = (u16) (gDiedemoCamera.phase + 1);
    }
}
