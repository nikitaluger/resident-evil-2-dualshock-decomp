s32 loadSelectSpritePrimitive(s32);
/* identical to func_80092F84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void prepareSpritePrimitive(s32 arg0);
s32 getSelectSpritePrimitive(s32 index);
s32 func_80092F3C(s32 arg0);
M2C_UNK setupGpuPrimitive(void *primitive, s32 value);
extern u8 gSpriteTexPage[];
extern u8 gSpriteTexClut;

/* Sets up a sprite primitive's texture page and CLUT, advancing the texPage pointer
 * and calling the GTE/GPU setup helpers; used for select-screen sprites. */
void setupSpriteTexturePage(s32 arg0) {
    u8 sp10[0x18];
    s16 *temp_a1;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 var_v0;
    s32 var_v1;
    void *temp_s0;
    void *temp_v1;
    s32 temp_a1_2;

    loadSelectSpritePrimitive(arg0);
    temp_s0 = getSelectSpritePrimitive((s32) sp10);
    temp_a1 = M2C_FIELD(temp_s0, s16 **, 0xC);
    temp_v0 = gSpriteTexPage[0] << 6;
    if ((u8) gSpriteTexPage[0] >= 0x10U) {
        var_v0 = temp_v0 - 0x400;
    } else {
        var_v0 = temp_v0;
    }
    M2C_FIELD(temp_a1, s16 *, 0) = var_v0;
    M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0xC), s16 *, 2) = (s16) (((u8) gSpriteTexPage[0] >= 0x10U) << 8);
    setupGpuPrimitive(M2C_FIELD(temp_s0, M2C_UNK **, 0xC), M2C_FIELD(temp_s0, s32 *, 0x10));
    temp_v0_2 = M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 0xC), s16 *, 4);
    var_v1 = temp_v0_2 + 0x3F;
    if (var_v1 < 0) {
        var_v1 = temp_v0_2 + 0x7E;
    }
    gSpriteTexPage[0] += var_v1 >> 6;
    if (M2C_FIELD(temp_s0, s32 *, 8) != 0) {
        M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 4), s16 *, 2) = (s16) (gSpriteTexClut + 0x1E0);
        setupGpuPrimitive(M2C_FIELD(temp_s0, M2C_UNK **, 4), M2C_FIELD(temp_s0, s32 *, 8));
        gSpriteTexClut += M2C_FIELD(M2C_FIELD(temp_s0, M2C_UNK **, 4), u8 *, 6);
    }
    temp_v1 = M2C_FIELD(temp_s0, M2C_UNK **, 4);
    M2C_FIELD(temp_v1, u16 *, 2) = (u16) (M2C_FIELD(temp_v1, u16 *, 2) + 1);
    temp_a1_2 = arg0 + 0x10220;
    M2C_FIELD(temp_s0, s32 *, 8) = temp_a1_2;
    setupGpuPrimitive(M2C_FIELD(temp_s0, M2C_UNK **, 4), temp_a1_2);
    prepareSpritePrimitive(0);
}
