/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 gSpuReverbMode;

/**
 * Returns the current SPU reverb mode stored in gSpuReverbMode. It is the read side of the reverb-mode
 * setting, paired with spuSetReverbMode.
 */
s16 getSpuReverbMode(void) {
    return gSpuReverbMode;
}
