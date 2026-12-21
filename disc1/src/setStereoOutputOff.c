/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 svStereoMono;

/* Switches the sound output back to stereo (svStereoMono = 0, mono off). */ void setStereoOutputOff(void) {
    svStereoMono = 0;
}
