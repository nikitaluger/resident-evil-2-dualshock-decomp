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

typedef void (*StatusSubRoutine)(void);

extern StatusSubRoutine statusSubRoutineTable[];
extern u8 gStatusSubRoutine;
extern u8 gStatusViewMode;

s32 getPlayerCondition(void);
void statusItemDisp(void);
void drawMenuStatusPrims(void);
void drawStatusWindow(void);
void drawWindowFrame(s32 arg0);
void drawStatusGaugePrims(void);
void drawItemListPanel(void);
void drawEquipSelectionSprites(void);
void statusDrawEcg(s32 arg0);
void drawStatusItemPrim(s32 arg0);

/**
 * Runs the status-screen sub-routine selected by gStatusSubRoutine, then, while the
 * status view is active (gStatusViewMode == 0), redraws the whole status screen in a
 * fixed order: item primitive and item list, equipment sprites, the ECG trace for the
 * player's condition, the status window and frame, and finally the gauges.
 */
void updateStatusScreen(void) {
    statusSubRoutineTable[gStatusSubRoutine]();
    if (gStatusViewMode == 0) {
        drawStatusItemPrim(1);
        drawItemListPanel();
        statusItemDisp();
        drawEquipSelectionSprites();
        statusDrawEcg(getPlayerCondition());
        drawMenuStatusPrims();
        drawStatusWindow();
        drawWindowFrame(0);
        drawStatusGaugePrims();
    }
}
