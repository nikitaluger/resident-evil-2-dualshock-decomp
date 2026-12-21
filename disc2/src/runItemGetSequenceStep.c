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

s32 getEcgState();
void drawStatusItemQuantities();
void drawStatusSelectionCursor();
void drawStatusScreenQuad();
void drawStatusWindowFrame(s32);
void drawStatusItemGrid();
void drawItemList();
void drawEquipSelectionSprites();
void drawStatusEcg(s32);
void drawStatusItemPrim(s32);
extern s32 *gItemGetSequenceFuncs;
extern u8 gItemGetSequenceStep;
extern u8 gFileViewerFlag;

/**
 * Dispatches the current item-get sequence step through gItemGetSequenceFuncs,
 * then draws the status screen (items, quantities, selection cursor, ecg,
 * window frame and item grid) when the file viewer is not active.
 */
void runItemGetSequenceStep(void) {
    void (*stepFunc)(void);
    stepFunc = (void (*)(void))(*(&gItemGetSequenceFuncs + gItemGetSequenceStep));
    stepFunc();
    if (gFileViewerFlag == 0) {
        drawStatusItemPrim(1);
        drawItemList();
        drawStatusItemQuantities();
        drawEquipSelectionSprites();
        drawStatusEcg(getEcgState());
        drawStatusSelectionCursor();
        drawStatusScreenQuad();
        drawStatusWindowFrame(0);
        drawStatusItemGrid();
    }
}
