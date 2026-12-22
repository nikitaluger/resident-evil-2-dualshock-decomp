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

M2C_UNK biosA0Printf(); /* extern */
extern M2C_UNK D_800122F8;
extern M2C_UNK D_80012318;
extern M2C_UNK D_80012334;
extern M2C_UNK D_8001235C;
extern M2C_UNK D_80012374;
extern M2C_UNK D_8001238C;
extern u8 cdCommandStatusCode;
extern u8 cdStatusDetail;
extern u8 cdLastCommandParam0;
extern u8 D_800AD23F;
extern u8 cdLastCommandWord;
extern s32 cdMode;
extern s32 cdPhase;
extern s32 cdSubPhase;
extern s32 cdCommandBusy;
extern s32 cdWaitTimer;
extern s32 cdCmdTimer;
extern s32 gCdIssueCallback;
extern s32 cdCommandCallback;
extern s32 gCdEventHandler;

/**
 * Prints a debug dump of the CD/DS system status, including command state, last command bytes,
 * execution/timer counters, and registered callbacks.
 */
void cdPrintSystemStatus(void) {
    biosA0Printf(&D_800122F8);
    biosA0Printf(&D_80012318, cdMode, cdPhase, cdSubPhase);
    biosA0Printf(&D_80012334, (s32) cdCommandStatusCode, (s32) cdStatusDetail, (s32) cdLastCommandParam0, (s32) D_800AD23F, (s32) cdLastCommandWord);
    biosA0Printf(&D_8001235C, cdCommandBusy);
    biosA0Printf(&D_80012374, cdWaitTimer, cdCmdTimer);
    biosA0Printf(&D_8001238C, gCdIssueCallback, cdCommandCallback, gCdEventHandler);
}
