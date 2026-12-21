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

void fadeMovieVolume(void);
void dsSetIntrFlag1(s32);
void dsSetIntrCallback(s32);
M2C_UNK setDsEventHook(M2C_UNK);
M2C_UNK dsCQEnqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK closeCdSystem(void);
M2C_UNK spuSetInputMix(M2C_UNK, M2C_UNK, M2C_UNK);

/**
 * Closes the movie playback system: fades the movie volume to zero, clears the
 * DS interrupt flag and callback, detaches the DS event hook, enqueues a DS
 * command 9 to shut down the DS thread, closes the CD system, and mutes both
 * SPU input mixes (CD mix/reverb, external mix/reverb).
 */
void closeMovie(void) {
    fadeMovieVolume();
    dsSetIntrFlag1(0);
    dsSetIntrCallback(0);
    setDsEventHook(0);
    dsCQEnqueue(9, 0, 0, -1);
    closeCdSystem();
    spuSetInputMix(0, 0, 0);
}
