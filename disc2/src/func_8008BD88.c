/* identical to func_8008BDD0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_8009884C(); /* extern */
extern M2C_UNK D_800122F8;
extern M2C_UNK D_80012318;
extern M2C_UNK D_80012334;
extern M2C_UNK D_8001235C;
extern M2C_UNK D_80012374;
extern M2C_UNK D_8001238C;
extern u8 D_800AD1F8;
extern u8 D_800AD1F9;
extern u8 D_800AD1FA;
extern u8 D_800AD1FB;
extern u8 D_800AD1FC;
extern s32 D_800AD210;
extern s32 D_800AD214;
extern s32 D_800AD218;
extern s32 D_800AD21C;
extern s32 D_800AD234;
extern s32 D_800AD238;
extern s32 D_800C3EC0;
extern s32 D_800C3EC4;
extern s32 D_800C3EC8;

void func_8008BD88(void) {
    func_8009884C(&D_800122F8);
    func_8009884C(&D_80012318, D_800AD210, D_800AD214, D_800AD218);
    func_8009884C(&D_80012334, (s32) D_800AD1F8, (s32) D_800AD1F9, (s32) D_800AD1FA, (s32) D_800AD1FB, (s32) D_800AD1FC);
    func_8009884C(&D_8001235C, D_800AD21C);
    func_8009884C(&D_80012374, D_800AD234, D_800AD238);
    func_8009884C(&D_8001238C, D_800C3EC0, D_800C3EC4, D_800C3EC8);
}
