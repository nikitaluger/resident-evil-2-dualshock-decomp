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

void printText();
extern char gCursorMark[];
extern void *gSelectMenuWork;

/**
 * Draws the menu cursor mark at (x, y) unless gSelectMenuWork->cdisp says the
 * cursor is hidden. Shared by the select and memory-card screens.
 */
void drawSelectMenuCursor(s32 x, s32 y) {
    if (((SelectMenuWorkHead *)gSelectMenuWork)->cdisp == 0) {
        printText(x, y, 0, 0, (s32) &gCursorMark, 0);
    }
}
