/* identical to func_8003B9E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
void loadTimImage(void *arg0);
void setTmdTexture(s32 arg0, void *arg1, s32 arg2, s32 arg3);
s32 setupEnemyPartsWork(void *arg0, s32 arg1);
s32 linkEnemyPartsWork(void *arg0, s32 arg1, void *arg2, s32 arg3);
extern u8 gSpriteTexPage;
extern u8 gSpriteTexClut;

/* Initialize an enemy model from TMD data: store the texture page/clut, load the TIM texture, set up TMD texture pointers, build and link the enemy's parts, then return the data pointer aligned past the parts. */ u32 initEnemyPartsModel(s8 *enemy, u32 data, u8 tpage, u8 clut) {
    s32 *offs;
    s32 *pTmd;
    u32 base;

    offs = (s32 *)(data + *(s32 *)data);
    M2C_FIELD(enemy, s32 **, 0x17C) = (s32 *)(data + offs[0]);
    M2C_FIELD(enemy, s32 **, 0x108) = (s32 *)(data + offs[1]);
    M2C_FIELD(enemy, u8 *, 0x105) = clut;
    M2C_FIELD(enemy, u8 *, 0x104) = tpage;
    M2C_FIELD(enemy, s32 **, 0x14) = (s32 *)(data + offs[2]);
    gSpriteTexClut = clut;
    gSpriteTexPage = tpage;
    do { loadTimImage((void *)(data + offs[3])); } while (0);
    prepareSpritePrimitive(0);
    setTmdTexture(1, M2C_FIELD(enemy, s32 **, 0x14), tpage, clut);
    pTmd = M2C_FIELD(enemy, s32 **, 0x14);
    M2C_FIELD(enemy, s32 **, 0x14) = pTmd + 3;
    M2C_FIELD(enemy, s32 **, 0x1C) = pTmd + 10;
    base = data + offs[3];
    data = -(-(base + 4) + 4);
    linkEnemyPartsWork(enemy, setupEnemyPartsWork(enemy, base), M2C_FIELD(enemy, s32 **, 0x108), 1);
    M2C_FIELD(enemy, s16 *, 0x1DE) = 0x1000;
    return data;
}
