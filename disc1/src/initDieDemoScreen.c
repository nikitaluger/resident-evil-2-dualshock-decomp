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

M2C_UNK Mapping_tim(M2C_UNK);                     /* extern */
M2C_UNK initDieScreenMesh();                            /* extern */
M2C_UNK setupBloodSprites();                            /* extern */
extern s32 gSystemFlg;
extern s16 gTimVramXCursor;
extern s16 gDieSprCtr2;
extern void *gDieSpr;

/**
 * Death-demo screen setup, run at the start of each die-demo sequence step:
 * resets the TIM VRAM cursor and maps the die-demo texture, points the DIESPR
 * sprite work at its work area and clears its counters, rebuilds the screen
 * mesh, and builds the blood sprites unless the blood-death flag is set.
 */
void initDieDemoScreen(void) {
    gTimVramXCursor = 0x1F15;
    Mapping_tim(0x80198000);
    gDieSpr = (void *)0x801AD000;
    *(s16 *)0x801AD000 = 0;
    gDieSprCtr2 = 0;
    initDieScreenMesh();
    if (!(gSystemFlg & 0x800)) {
        setupBloodSprites();
    }
}
