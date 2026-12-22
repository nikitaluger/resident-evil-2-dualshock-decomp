/* identical to runMapScreenFrame in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched) */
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

void drawMapRoomHighlight(void);                       /* extern */
void drawMapScreenGrid(void);                          /* extern */

typedef void (*MapFrameHandler)(void);

/* Per-step handlers for the map screen's fade-in / input / fade-out sequence;
 * the step is the shared status-screen sequence counter. */
extern MapFrameHandler gMapScreenFrameHandlers[];
extern u8 gItemGetSequenceStep;

/**
 * Runs one frame of the map screen: dispatches the handler for the current
 * status-screen sequence step, then draws the room highlight and the map grid.
 */
void runMapScreenFrame(void) {
    gMapScreenFrameHandlers[gItemGetSequenceStep]();
    drawMapRoomHighlight();
    drawMapScreenGrid();
}
