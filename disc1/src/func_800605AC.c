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

void enemyAiUpdateTurnMode(void *arg0, u32 arg1, u32 arg2);
void enemyAiSelectAction(void *arg0, u32 arg1, u32 arg2);

void func_800605AC(void *pEm, u32 Kan, u32 Seq) {
    u32 blink;
    u8 cool;

    if (M2C_FIELD(pEm, u16 *, 0xE) & 0x8000) {
        blink = (u8)((M2C_FIELD(pEm, u8 *, 0x223) + 1) & 0x7F);
        M2C_FIELD(pEm, u8 *, 0x223) = blink;
        if (0x3C < blink) {
            M2C_FIELD(pEm, u8 *, 0x223) = blink | 0x80;
        }
    } else {
        M2C_FIELD(pEm, u8 *, 0x223) = 0;
    }
    cool = (s8)M2C_FIELD(pEm, u8 *, 0x22A);
    if (cool != 0) {
        M2C_FIELD(pEm, u8 *, 0x22A) = (u8)(cool - 1);
    }
    if ((M2C_FIELD(pEm, u8 *, 8) == 0x45) || (M2C_FIELD(pEm, u8 *, 8) == 0x4F)) {
        enemyAiSelectAction(pEm, Kan, Seq);
    } else {
        enemyAiUpdateTurnMode(pEm, Kan, Seq);
    }
}
