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

void *findHitEntity(s32 *arg0, s32 arg1, s32 arg2);
void padVibSet0(s32 arg0, s32 arg1);
void padVibFadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 espSpawn(s32 arg0, s16 arg1, void *arg2, void *arg3);
extern void *gIdentityMatrix;
extern s16 D_800CFE10;
extern s8 D_800CFE12;
extern u8 D_800D4B83[];
extern void *gEspCurrent;

void func_80023B94(void) {
    s32 tvec[3];
    s8 *pl;
    u8 *pDummy;

    tvec[0] = M2C_FIELD(gEspCurrent, s16 *, 0x34);
    tvec[1] = M2C_FIELD(gEspCurrent, s16 *, 0x36);
    tvec[2] = M2C_FIELD(gEspCurrent, s16 *, 0x38);
    pl = (s8 *)findHitEntity(tvec, 0x12C, 5);
    if (pl != 0) {
        if (M2C_FIELD(pl, u8 *, 8) < 0x10) {
            D_800CFE10 = 0x1518;
            D_800CFE12 = 0x1E;
            padVibSet0(8, 0);
            padVibFadeSet(0xE, 0xB4, 0x3C, 0);
        } else {
            pDummy = D_800D4B83;
            *pDummy |= 1;
        }
        espSpawn(0x030F2000, M2C_FIELD(gEspCurrent, s16 *, 0x22), &gIdentityMatrix, (s8 *)gEspCurrent + 0x34);
    }
}
