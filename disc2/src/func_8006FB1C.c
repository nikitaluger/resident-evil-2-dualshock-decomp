/* identical to func_8006FB64 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK func_80071094();                            /* extern */
M2C_UNK drawStatusItemQuantities();                            /* extern */
M2C_UNK drawStatusScreenQuad();                            /* extern */
M2C_UNK drawItemList();                            /* extern */
M2C_UNK drawEquipSelectionSprites();                            /* extern */
extern M2C_UNK D_800A9B70;
extern u8 gItemGetSequenceStep;
extern s8 D_800D5BBE;

void func_8006FB1C(void) {
    D_800D5BBE = 1;
    ((void (*)()) *((M2C_UNK *)((s8 *)&D_800A9B70 + (gItemGetSequenceStep * 4))))();
    func_80071094();
    drawItemList();
    drawStatusItemQuantities();
    drawEquipSelectionSprites();
    drawStatusScreenQuad();
}
