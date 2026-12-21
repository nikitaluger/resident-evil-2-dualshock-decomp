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

M2C_UNK renderItemBoxScreen();                            /* extern */
M2C_UNK statusItemDisp();                            /* extern */
M2C_UNK drawStatusWindow();                            /* extern */
M2C_UNK drawItemListPanel();                            /* extern */
M2C_UNK drawEquipSelectionSprites();                            /* extern */
extern M2C_UNK gStatusUpdateTable;
extern u8 gStatusSubRoutine;
extern s8 gStatusExitFlg;

/**
 * Status/item screen update: sets the status exit flag, dispatches the current sub-routine handler
 * from gStatusUpdateTable, then draws the item box, item list panel, status window and equip selection
 * sprites.
 */
void statusScreenUpdate(void) {
    gStatusExitFlg = 1;
    ((void (*)()) *((M2C_UNK *)((s8 *)&gStatusUpdateTable + (gStatusSubRoutine * 4))))();
    renderItemBoxScreen();
    drawItemListPanel();
    statusItemDisp();
    drawEquipSelectionSprites();
    drawStatusWindow();
}
