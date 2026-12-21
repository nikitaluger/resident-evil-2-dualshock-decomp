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

M2C_UNK setFt4PrimBufferBase(void);            /* extern */
extern Ft4PrimSlot gPrimFt4Pool[];

/** Initializes all 0x300 POLY_FT4 slots of gPrimFt4Pool with a 9-word tag and
 * the grey POLY_FT4 color word, then selects the active buffer half through
 * setFt4PrimBufferBase. */
void initFt4PrimPool(void) {
    Ft4PrimSlot *pSlot;
    s32 count;

    pSlot = gPrimFt4Pool;
    count = 0x300;
    do {
        pSlot->tag = 0x09000000;
        pSlot->color = 0x2C808080;
        pSlot += 1;
        count -= 1;
    } while (count != 0);
    setFt4PrimBufferBase();
}
