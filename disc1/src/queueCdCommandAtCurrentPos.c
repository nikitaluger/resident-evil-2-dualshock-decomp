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

u8 getCdPrevStatusDetail(void); /* matched callee */
void * getCdPosition(void); /* matched callee */
u8 getCdCommandByte(void); /* matched callee */
s32 cdPosToFrameCount(void *); /* matched callee */
M2C_UNK DsQueueCommandForPos(s32, void *, s32, M2C_UNK *, s32); /* extern */
M2C_UNK setDsEventHook(M2C_UNK);                     /* extern */
extern s32 gDsSectorPos;
extern M2C_UNK dsCommandCallback;

/**
 * Disables the DS event hook, records the current disc position as a sector number in gDsSectorPos,
 * then queues the pending CD command at that position with dsCommandCallback as its completion
 * handler. Called from the CD ready callback to service the next request.
 */
void queueCdCommandAtCurrentPos(void) {
    s32 mode;
    void *pos;

    setDsEventHook(0);
    gDsSectorPos = cdPosToFrameCount(getCdPosition());
    mode = getCdPrevStatusDetail() & 0xFF;
    pos = getCdPosition();
    DsQueueCommandForPos(mode, pos, getCdCommandByte() & 0xFF, &dsCommandCallback, -1);
}
