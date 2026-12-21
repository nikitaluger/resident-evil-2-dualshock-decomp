/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 svDamper;

/**
 * Sets the sound/voice damper state to 2 (damper on).
 */
void setSvDamper(void) {
    svDamper = 2;
}
