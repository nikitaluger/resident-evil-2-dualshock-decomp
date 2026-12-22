/* identical to loadSelectScreenTexture in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK cdReadSectors(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK setupSpriteTexturePage(M2C_UNK);                     /* extern */
extern s16 gSpriteTexPage;
extern M2C_UNK D_801BFA24;

extern char gMcSaveSearchPatternBio2[];
/**
 * Loads the select-screen texture data from CD files 0xCF and 0xD0 into the two overlay buffers,
 * points the sprite texture page at 0xF1A and uploads the second buffer to VRAM via
 * setupSpriteTexturePage. Called by initSelectScreen before the sprite primitives are built.
 */
void loadSelectScreenTexture(void) {
    cdReadSectors(0xCF, 0x80198000, 0, &D_801BFA24);
    cdReadSectors(0xD0, 0x80100000, 0, gMcSaveSearchPatternBio2 /* not null-terminated */);
    gSpriteTexPage = 0xF1A;
    setupSpriteTexturePage(0x80100000);
}
