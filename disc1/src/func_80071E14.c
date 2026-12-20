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

s32 func_80069538();                                /* extern */
M2C_UNK statusItemDisp();                            /* extern */
M2C_UNK drawMenuStatusPrims();                            /* extern */
M2C_UNK drawStatusWindow();                            /* extern */
M2C_UNK drawWindowFrame(M2C_UNK);                     /* extern */
M2C_UNK drawStatusGaugePrims();                            /* extern */
M2C_UNK drawItemListPanel();                            /* extern */
M2C_UNK drawEquipSelectionSprites();                            /* extern */
M2C_UNK statusDrawEcg(s32);                         /* extern */
M2C_UNK drawStatusItemPrim(M2C_UNK);                     /* extern */
extern M2C_UNK D_800A9C9C;
extern u8 gStatus_Sub_rtn0;
extern u8 D_800D5C09;

void func_80071E14(void) {
    ((void (*)()) *(&D_800A9C9C + gStatus_Sub_rtn0))();
    if (D_800D5C09 == 0) {
        drawStatusItemPrim(1);
        drawItemListPanel();
        statusItemDisp();
        drawEquipSelectionSprites();
        statusDrawEcg(func_80069538());
        drawMenuStatusPrims();
        drawStatusWindow();
        drawWindowFrame(0);
        drawStatusGaugePrims();
    }
}
