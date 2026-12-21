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

/* Status sub-routine handler table: an array of function pointers indexed by
 * gStatusSubRoutine (entries include itemStatusCursorUpdate and mapScreenMain). */
extern M2C_UNK gStatusSubRoutineTable;
extern u8 gStatusSubRoutine;

s32 getPlayerCondition();
M2C_UNK statusItemDisp();
M2C_UNK drawMenuStatusPrims();
M2C_UNK drawStatusWindow();
M2C_UNK drawStatusGaugePrims();
M2C_UNK drawItemListPanel();
M2C_UNK drawEquipSelectionSprites();
M2C_UNK statusDrawEcg(s32);

/**
 * Draws one frame of the status screen: runs the current status sub-routine
 * from gStatusSubRoutineTable, then draws the item list panel, the item status
 * text, the equip selection sprites, the ECG, the menu primitives, the status
 * window and the gauge.
 */
void drawStatusScreen(void) {
    ((void (*)()) *(&gStatusSubRoutineTable + gStatusSubRoutine))();
    drawItemListPanel();
    statusItemDisp();
    drawEquipSelectionSprites();
    statusDrawEcg(getPlayerCondition());
    drawMenuStatusPrims();
    drawStatusWindow();
    drawStatusGaugePrims();
}
