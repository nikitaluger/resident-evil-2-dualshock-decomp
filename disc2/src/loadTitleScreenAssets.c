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

M2C_UNK cdReadSectors(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK loadTimImage(M2C_UNK);                     /* extern */
extern s16 gSpriteTexPage;
extern char diedemoFile0D[];   /* "DIED0D.DIE" */

/** Loads the assets the title screen needs before its menu appears: reads the
 *  diedemo overlay (file 0xE5) and the title-moji background (file 0xE6) from
 *  the CD, sets the sprite texture page and decodes the TIM image just loaded.
 *  The diedemo name passed to the CD read is the tail of "DIED0D.DIE". */
void loadTitleScreenAssets(void) {
    cdReadSectors(0xE5, 0x80132420, 0, (M2C_UNK *)(diedemoFile0D + 4));
    cdReadSectors(0xE6, 0x8011A000, 0, "Tmoji BG");
    gSpriteTexPage = 0x1E08;
    loadTimImage(0x8011A000);
}
