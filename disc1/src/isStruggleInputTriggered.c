/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gKeyTrigger;

/**
 * Returns nonzero when any struggle/wake-up button was newly triggered, used to shorten knockdown and
 * push recovery timers.
 */
s32 isStruggleInputTriggered(void) {
    return (gKeyTrigger & 0x34F) != 0;
}
