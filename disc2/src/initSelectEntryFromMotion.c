/* identical to func_801C16E4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern s8 gSaveScreenWork[];
extern M2C_UNK gSelectSlotTable;

/**
 * Initializes the select entry for a motion work: clears its callback/colors,
 * sets radius, and copies its world position from the motion source table.
 */
void initSelectEntryFromMotion(void *work) {
    void *entry;

    entry = (M2C_FIELD(work, u8 *, 4) * 0x10) + gSaveScreenWork;
    M2C_FIELD(entry, s8 *, 4) = 1;
    M2C_FIELD(entry, s32 *, 0) = 0;
    M2C_FIELD(entry, s16 *, 0xE) = 0x1F40;
    M2C_FIELD(entry, s8 *, 5) = 0;
    M2C_FIELD(entry, s8 *, 6) = 0;
    M2C_FIELD(entry, s8 *, 7) = 0;
    M2C_FIELD(entry, s16 *, 8) = (s16) (*((M2C_UNK *)((s8 *)&gSelectSlotTable + 0x74 + (M2C_FIELD(work, u8 *, 4) * 0x14))) + 0x4B0);
    M2C_FIELD(entry, s16 *, 0xA) = (s16) (*((M2C_UNK *)((s8 *)&gSelectSlotTable + 0x78 + (M2C_FIELD(work, u8 *, 4) * 0x14))) - 0x3E8);
    M2C_FIELD(entry, s16 *, 0xC) = (s16) *((M2C_UNK *)((s8 *)&gSelectSlotTable + 0x7C + (M2C_FIELD(work, u8 *, 4) * 0x14)));
}
