/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s16 g_svmStereoSense;

/**
 * Switches the sound output to monaural by setting the SVM stereo/mono flag; the voice mixer then
 * folds each voice's left/right volumes together while this flag is 1.
 */
void setVoiceMonoMode(void) {
    g_svmStereoSense = 1;
}
