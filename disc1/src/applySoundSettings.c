/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void startSeqTickTimer(void); /* matched callee */
M2C_UNK spuSetInputMix(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK setMasterVolume(s16, s16);                    /* extern */
M2C_UNK spuSetReverbDepthLR(s16, s16);                    /* extern */
M2C_UNK spuSetSerialVolume(M2C_UNK, s16, s16);           /* extern */
extern s16 gSerialVolumeL;
extern s16 gSerialVolumeR;
extern s16 gReverbDepthL;
extern s16 gReverbDepthR;
extern s16 gMasterVolumeL;
extern s16 gMasterVolumeR;

/**
 * Applies the stored SPU mixer settings: master volume, reverb depth, input mix and serial/CD volume.
 * When the low byte of flags is set it also restarts the sequencer tick timer. Called at the end of
 * sound-system initialisation.
 */
void applySoundSettings(s32 flags) {
    if (flags & 0xFF) {
        startSeqTickTimer();
    }
    setMasterVolume(gMasterVolumeL, gMasterVolumeR);
    spuSetReverbDepthLR(gReverbDepthL, gReverbDepthR);
    spuSetInputMix(0, 0, 0);
    spuSetSerialVolume(0, gSerialVolumeL, gSerialVolumeR);
}
