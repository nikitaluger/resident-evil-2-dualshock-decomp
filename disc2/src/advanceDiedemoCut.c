/* adapted from similar verified C in advanceDiedemoCut in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

M2C_UNK updateDiedemoCamera();                            /* extern */
M2C_UNK openDieDemoVab(M2C_UNK);                     /* extern */
extern u8 gCd;

typedef struct {
    char pad0[0x1B4];
    s16 m1B4;
    u16 m1B6;
    u16 m1B8;
    char pad1BA[0x28];
    s16 m1E2;
    s32 m1E4;
    char pad1E8[0x1];
    u8 m1E9;
    char pad1EA[0x6];
    void *m1F0;
} Rec_func_80190EEC_func_801936BC;
extern Rec_func_80190EEC_func_801936BC gDiedemoCamera;

/**
 * Advances the active death-demo camera cut: loads the die-demo VAB when ready, updates the camera,
 * ticks the cut timer, and resets/moves to the next cut when the timer exceeds the cut duration.
 */
void advanceDiedemoCut(void) {
    u16 cutTimer;

    if ((gCd == 0) && (gDiedemoCamera.m1E9 == 0)) {
        openDieDemoVab(0xC68);
        gDiedemoCamera.m1E9 = 1U;
    }
    updateDiedemoCamera();
    cutTimer = gDiedemoCamera.m1B8 + 1;
    gDiedemoCamera.m1B8 = cutTimer;
    if ((s32) M2C_FIELD(gDiedemoCamera.m1F0, u16 *, 0x14) < (s16) cutTimer) {
        gDiedemoCamera.m1E4 = 0;
        gDiedemoCamera.m1E2 = 0;
        gDiedemoCamera.m1B4 = 0;
        gDiedemoCamera.m1B8 = 0U;
        gDiedemoCamera.m1B6 = (u16) (gDiedemoCamera.m1B6 + 1);
    }
}
