/* identical to func_8006A774 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 getEcgState();                                /* extern */
M2C_UNK drawStatusItemQuantities();                            /* extern */
M2C_UNK drawStatusSelectionCursor();                            /* extern */
M2C_UNK drawStatusScreenQuad();                            /* extern */
M2C_UNK drawStatusItemGrid();                            /* extern */
M2C_UNK drawItemList();                            /* extern */
M2C_UNK drawEquipSelectionSprites();                            /* extern */
M2C_UNK drawStatusEcg(s32);                         /* extern */
extern M2C_UNK gItemGetSequenceStepTable;
extern u8 gItemGetSequenceStep;

/* Runs one step of the item-get status sequence: calls the step handler from the gItemGetSequenceStepTable jump table indexed by gItemGetSequenceStep, then redraws the item list, quantities, equip sprites, ECG bar, cursor, screen quad and item grid. */ void stepItemGetSequence(void) {
    ((void (*)()) *(&gItemGetSequenceStepTable + gItemGetSequenceStep))();
    drawItemList();
    drawStatusItemQuantities();
    drawEquipSelectionSprites();
    drawStatusEcg(getEcgState());
    drawStatusSelectionCursor();
    drawStatusScreenQuad();
    drawStatusItemGrid();
}
