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

extern s8 gAttenuatedMarkerTable[];
extern M2C_UNK buildSaveSlotIndex;

/**
 * Initializes one select-menu marker entry in gAttenuatedMarkerTable (stride 0x10) for the slot
 * selected by pMenu: clears its id and flag bytes, sets the display timer 0x1F40, and copies the
 * slot's world position from the save-slot table with fixed X/Y/Z adjustments. Called by
 * initSelectMenu.
 */
void initSelectMarker(void *pMenu) {
    void *pMarker;

    pMarker = (M2C_FIELD(pMenu, u8 *, 4) * 0x10) + gAttenuatedMarkerTable;
    M2C_FIELD(pMarker, s8 *, 4) = 1;
    M2C_FIELD(pMarker, s32 *, 0) = 0;
    M2C_FIELD(pMarker, s16 *, 0xE) = 0x1F40;
    M2C_FIELD(pMarker, s8 *, 5) = 0;
    M2C_FIELD(pMarker, s8 *, 6) = 0;
    M2C_FIELD(pMarker, s8 *, 7) = 0;
    M2C_FIELD(pMarker, s16 *, 8) = (s16) (*((M2C_UNK *)((s8 *)&buildSaveSlotIndex + 0x74 + (M2C_FIELD(pMenu, u8 *, 4) * 0x14))) + 0x4B0);
    M2C_FIELD(pMarker, s16 *, 0xA) = (s16) (*((M2C_UNK *)((s8 *)&buildSaveSlotIndex + 0x78 + (M2C_FIELD(pMenu, u8 *, 4) * 0x14))) - 0x3E8);
    M2C_FIELD(pMarker, s16 *, 0xC) = (s16) *((M2C_UNK *)((s8 *)&buildSaveSlotIndex + 0x7C + (M2C_FIELD(pMenu, u8 *, 4) * 0x14)));
}
