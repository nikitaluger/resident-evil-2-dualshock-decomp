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

void initSelectPlayerPartsWork(void *);
M2C_UNK initSelectPlayerParts();
extern M2C_UNK func_801C2B90;
extern M2C_UNK buildSaveSlotIndex;
extern M2C_UNK readMemoryCardDirectory;

/**
 * Initializes one select-menu entry work: clears its sub-work state, seeds its position, size and
 * matrix fields from the per-entry tables, stores the entry number, and sets the entry's angle fields
 * (entry 2 skips the angle).
 */
void initSelectMenuEntry(void *pWork, u32 entryNo) {
    s32 tblOfs;
    s32 tmp;
    s32 angle;
    s32 tblOfs2;
    void *pSub;

    pSub = M2C_FIELD(pWork, M2C_UNK **, 0x198);
    M2C_FIELD(pWork, s8 *, 0x1C1) = 8;
    M2C_FIELD(pWork, s16 *, 0x1D0) = 0;
    M2C_FIELD(pWork, s16 *, 0x1CC) = 0;
    M2C_FIELD(pWork, s16 *, 0x1C8) = 0;
    M2C_FIELD(pWork, s8 *, 0x1D3) = 0;
    M2C_FIELD(pWork, M2C_UNK **, 0x1B4) = pWork;
    M2C_FIELD(pWork, M2C_UNK **, 0x1B8) = pWork;
    M2C_FIELD(pWork, s8 *, 0x1C0) = 0;
    M2C_FIELD(pSub, s16 *, 0x5FC) = 0x60;
    M2C_FIELD(pSub, s16 *, 0x5FE) = 0x60;
    M2C_FIELD(pSub, s16 *, 0x600) = 0x200;
    M2C_FIELD(pSub, s16 *, 0x5F8) = 0;
    M2C_FIELD(pSub, s16 *, 0x5FA) = 0;
    M2C_FIELD(pSub, s16 *, 0x602) = 0x138;
    if (M2C_FIELD(pWork, u8 *, 8) == 1) {
        initSelectPlayerParts();
    }
    if (M2C_FIELD(pWork, u8 *, 8) == 0xE) {
        initSelectPlayerPartsWork(pWork);
    }
    tmp = entryNo * 4;
    tblOfs = (tmp + entryNo) * 4;
    M2C_FIELD(pWork, s32 *, 0x38) = (s32) *((M2C_UNK *)((s8 *)&buildSaveSlotIndex + 0x74 + tblOfs));
    M2C_FIELD(pWork, s32 *, 0x3C) = (s32) *((M2C_UNK *)((s8 *)&buildSaveSlotIndex + 0x78 + tblOfs));
    M2C_FIELD(pWork, s32 *, 0x40) = (s32) *((M2C_UNK *)((s8 *)&buildSaveSlotIndex + 0x7C + tblOfs));
    M2C_FIELD(pWork, u16 *, 0x74) = *(u16 *)((s8 *)&buildSaveSlotIndex + 0x80 + tblOfs);
    M2C_FIELD(pWork, u16 *, 0x76) = *(u16 *)((s8 *)&buildSaveSlotIndex + 0x82 + tblOfs);
    M2C_FIELD(pWork, u16 *, 0x78) = *(u16 *)((s8 *)&func_801C2B90 + tblOfs);
    M2C_FIELD(pWork, s8 *, 4) = entryNo;
    M2C_FIELD(pWork, s8 *, 5) = 0;
    M2C_FIELD(pWork, s8 *, 6) = 0;
    switch (entryNo) {
        case 0:
            angle = 0x800;
            break;
        case 1:
            angle = 0x400;
            break;
        case 2:
            M2C_FIELD(pWork, s32 *, 0x1F0) = 0;
            M2C_FIELD(pWork, s32 *, 0x1F4) = 0;
            goto done3;
        case 3:
            angle = 0xC00;
            break;
        default:
            angle = 0xC00;
            tblOfs2 = entryNo * 2;
            goto end;
    }
    M2C_FIELD(pWork, s32 *, 0x1F0) = angle;
    M2C_FIELD(pWork, s32 *, 0x1F4) = angle;
done3:
    tblOfs2 = entryNo * 2;
end:
    M2C_FIELD(pWork, s16 *, 0x146) = 0;
    M2C_FIELD(pWork, u16 *, 0x15E) = *(u16 *)((s8 *)&readMemoryCardDirectory + 0x124 + tblOfs2);
    M2C_FIELD(pWork, s32 *, 0x14C) = 0;
}
