/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 gSpuReverbMode;

/* Returns the SPU reverb mode stored in gSpuReverbMode (set by spuSetReverbType). */ s16 spuGetReverbMode(void) {
    return gSpuReverbMode;
}
