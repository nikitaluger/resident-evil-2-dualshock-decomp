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

M2C_UNK buildSlideLine(u8, s16, s16, s16);           /* extern */
extern void *gSlideWork;

typedef struct {
    char pad0[0x1C];
    void *pCmd;
} SlideTask;
typedef struct {
    char pad0[0x1];
    u8 lineNo;
    s16 slideOfs;
    s16 copyOfs;
} SlideLineCmd;
typedef struct {
    char pad0[0xA];
    s16 drawOfs;
} SlideWork;

/** SCD slide-line command: reads one 6-byte command (line number, horizontal
 *  slide offset, vertical copy offset) from the task's data stream, draws that
 *  single line with buildSlideLine using gSlideWork's draw offset, then advances
 *  the stream by 6. Always returns 1. */
s32 sceExecSlideLineCommand(void *pTask) {
    void *pCmd;

    pCmd = (((SlideTask *) pTask)->pCmd);
    buildSlideLine((((SlideLineCmd *) pCmd)->lineNo), (((SlideLineCmd *) pCmd)->slideOfs), (((SlideLineCmd *) pCmd)->copyOfs), (((SlideWork *) gSlideWork)->drawOfs));
    (((SlideTask *) pTask)->pCmd) = (void *) ((((SlideTask *) pTask)->pCmd) + 6);
    return 1;
}
