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

void func_80053470(void); /* matched callee */
M2C_UNK func_80010778(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_80052CA0();                            /* extern */
M2C_UNK func_80053138(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_800536C4();                            /* extern */
extern M2C_UNK D_800A74C8;
extern void *pRoom;
extern s32 gStopFlags;
extern s32 D_800D8CBC;
extern s8 D_800D8CC8;

void func_80053644(void) {
    func_80053470();
    if (!(gStopFlags & 0x02000000)) {
        func_80010778(0x1F800000, &D_800A74C8, 0x400);
        func_80052CA0();
        D_800D8CC8 = 0;
        D_800D8CBC = M2C_FIELD(pRoom, s32 *, 0x4C);
        func_80053138(0, 1);
        func_800536C4();
    }
}
