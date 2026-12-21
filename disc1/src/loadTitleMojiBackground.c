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

M2C_UNK CdRead(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK Mapping_tim(M2C_UNK);                     /* extern */
extern s16 gTimVramXCursor;
extern M2C_UNK gCdReadResult;

/**
 * Loads the title screen moji background TIM from CD into VRAM: reads disc
 * response data into gCdReadResult, issues a second CdRead to the "Tmoji BG"
 * buffer, sets the VRAM cursor to 0x1E08, then maps the TIM with Mapping_tim.
 */
void loadTitleMojiBackground(void) {
    CdRead(0xE5, 0x80132420, 0, &gCdReadResult);
    CdRead(0xE6, 0x8011A000, 0, "Tmoji BG");
    gTimVramXCursor = 0x1E08;
    Mapping_tim(0x8011A000);
}
