/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 svStereoMono;

/**
 * Enables stereo sound output by setting the stereo/mono flag to stereo.
 */
void setStereoOutputOn(void) {
    svStereoMono = 1;
}
