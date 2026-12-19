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

extern void (*gEspRoutines[])(void *);
extern s32 Player_Pos_y;
extern s16 D_800CFC90;
extern void *gEspCurrent;

void func_800228D8(void *arg0) {
    u16 tx;
    u16 ty;
    s32 iy;

    if ((Player_Pos_y + D_800CFC90) - 1000 < M2C_FIELD(gEspCurrent, s16 *, 0x36)) {
        gEspRoutines[M2C_FIELD(gEspCurrent, u8 *, 2)](arg0);
    } else {
        if ((s8)M2C_FIELD(gEspCurrent, u8 *, 0x1B) < 0x14) {
            tx = M2C_FIELD(gEspCurrent, u16 *, 4);
            M2C_FIELD(gEspCurrent, u16 *, 4) = tx + (s32)tx * 0x26 / 1000;
            M2C_FIELD(gEspCurrent, u8 *, 0x1B) = M2C_FIELD(gEspCurrent, u8 *, 0x1B) + 1;
        } else {
            M2C_FIELD(gEspCurrent, u16 *, 4) = M2C_FIELD(gEspCurrent, u16 *, 4);
        }
        ty = M2C_FIELD(gEspCurrent, u16 *, 6);
        iy = ty;
        M2C_FIELD(gEspCurrent, u16 *, 6) = ty + iy / 200;
    }
}
