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

extern void *gEspWork;

/* Two views of the ESP work block (see gEspWork): the burst counter and the
 * state word at 0x12 (bit 1 = effect running). */
typedef struct {
    char pad0[0x2];
    s8 burstCnt;       /* 0x02: frames left in the current burst */
    char pad3[0xF];
    u16 state;         /* 0x12: bit 1 set while the effect is active */
} EspBurstState;
typedef struct {
    char pad0[0x3];
    s8 hitFlg;         /* 0x03: non-zero while a spark is shown */
    char pad4[0x4];
    s8 sparkFlg;       /* 0x08: non-zero while a spark is shown */
    char pad9[0x3];
    s16 hitAngle;      /* 0x0C: angle the spark is drawn at */
} EspSparkState;

/**
 * Ends the ESP (spark) effect: restarts the burst counter, drops both spark
 * flags, clears the drawn spark angle and clears bit 1 of the effect state
 * word so nothing more is drawn until the effect is started again.
 */
void stopEspEffect(void) {
    void *pEsp;

    (((EspBurstState *) gEspWork)->burstCnt) = 0x40;
    pEsp = gEspWork;
    (((EspSparkState *) pEsp)->sparkFlg) = 0;
    (((EspSparkState *) pEsp)->hitFlg) = 0;
    (((EspSparkState *) pEsp)->hitAngle) = 0;
    (((EspBurstState *) gEspWork)->state) = (u16) ((((EspBurstState *) gEspWork)->state) & 0xFFFD);
}
