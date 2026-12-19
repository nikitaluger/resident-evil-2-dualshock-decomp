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

s32 Rnd();
s32 espSpawn();
extern void *gEspCurrent;

void func_800238E4(void) {
    u8 type;
    s32 n;
    s32 dir;
    u32 code;
    s8 *pEsp;

    type = M2C_FIELD(gEspCurrent, u8 *, 0x1E);
    n = 10;
    do {
        n--;
        dir = (s16)(M2C_FIELD(gEspCurrent, s16 *, 0x22) + (Rnd() % 30) * 400);
        code = 0x1A000000 | M2C_FIELD(gEspCurrent, u16 *, 0x3A);
        espSpawn(((type & 0xF8) << 16) | code, dir, M2C_FIELD(gEspCurrent, void **, 0x6C), (s8 *)gEspCurrent + 0x2C);
    } while (n != 0);
    pEsp = (s8 *)gEspCurrent;
    M2C_FIELD(pEsp, u8 *, 1) = 0;
    M2C_FIELD(pEsp, u8 *, 0) = 0;
    M2C_FIELD(pEsp, u16 *, 0x18) = 0;
}
