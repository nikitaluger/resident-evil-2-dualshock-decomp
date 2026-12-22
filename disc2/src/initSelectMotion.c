/* adapted from similar verified C in initSelectMotion in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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

void initSelectMotionModeE(void *);
M2C_UNK initSelectMotionWork();
extern M2C_UNK func_801C2B90;
extern M2C_UNK gSelectSlotTable;
extern M2C_UNK func_801C394C;

/**
 * Initialises one select-screen motion work for a motion id: resets its aim and render fields, copies
 * the motion's position and view parameters from the motion tables, and picks the aim speed (motion 2
 * keeps a zero speed). Some id/mode combinations also run the aim-pose setup.
 */
void initSelectMotion(void *work, u32 motionId) {
    s32 tableOfs;
    s32 tableScale;
    s32 aimSpeed;
    s32 iconOfs;
    void *pParts;

    pParts = M2C_FIELD(work, M2C_UNK **, 0x198);
    M2C_FIELD(work, s8 *, 0x1C1) = 8;
    M2C_FIELD(work, s16 *, 0x1D0) = 0;
    M2C_FIELD(work, s16 *, 0x1CC) = 0;
    M2C_FIELD(work, s16 *, 0x1C8) = 0;
    M2C_FIELD(work, s8 *, 0x1D3) = 0;
    M2C_FIELD(work, M2C_UNK **, 0x1B4) = work;
    M2C_FIELD(work, M2C_UNK **, 0x1B8) = work;
    M2C_FIELD(work, s8 *, 0x1C0) = 0;
    M2C_FIELD(pParts, s16 *, 0x5FC) = 0x60;
    M2C_FIELD(pParts, s16 *, 0x5FE) = 0x60;
    M2C_FIELD(pParts, s16 *, 0x600) = 0x200;
    M2C_FIELD(pParts, s16 *, 0x5F8) = 0;
    M2C_FIELD(pParts, s16 *, 0x5FA) = 0;
    M2C_FIELD(pParts, s16 *, 0x602) = 0x138;
    if (M2C_FIELD(work, u8 *, 8) == 1) {
        initSelectMotionWork();
    }
    if (M2C_FIELD(work, u8 *, 8) == 0xE) {
        initSelectMotionModeE(work);
    }
    tableScale = motionId * 4;
    tableOfs = (tableScale + motionId) * 4;
    M2C_FIELD(work, s32 *, 0x38) = (s32) *((M2C_UNK *)((s8 *)&gSelectSlotTable + 0x74 + tableOfs));
    M2C_FIELD(work, s32 *, 0x3C) = (s32) *((M2C_UNK *)((s8 *)&gSelectSlotTable + 0x78 + tableOfs));
    M2C_FIELD(work, s32 *, 0x40) = (s32) *((M2C_UNK *)((s8 *)&gSelectSlotTable + 0x7C + tableOfs));
    M2C_FIELD(work, u16 *, 0x74) = *(u16 *)((s8 *)&gSelectSlotTable + 0x80 + tableOfs);
    M2C_FIELD(work, u16 *, 0x76) = *(u16 *)((s8 *)&gSelectSlotTable + 0x82 + tableOfs);
    M2C_FIELD(work, u16 *, 0x78) = *(u16 *)((s8 *)&func_801C2B90 + tableOfs);
    M2C_FIELD(work, s8 *, 4) = motionId;
    M2C_FIELD(work, s8 *, 5) = 0;
    M2C_FIELD(work, s8 *, 6) = 0;
    switch (motionId) {
        case 0:
            aimSpeed = 0x800;
            break;
        case 1:
            aimSpeed = 0x400;
            break;
        case 2:
            M2C_FIELD(work, s32 *, 0x1F0) = 0;
            M2C_FIELD(work, s32 *, 0x1F4) = 0;
            goto done3;
        case 3:
            aimSpeed = 0xC00;
            break;
        default:
            aimSpeed = 0xC00;
            iconOfs = motionId * 2;
            goto end;
    }
    M2C_FIELD(work, s32 *, 0x1F0) = aimSpeed;
    M2C_FIELD(work, s32 *, 0x1F4) = aimSpeed;
done3:
    iconOfs = motionId * 2;
end:
    M2C_FIELD(work, s16 *, 0x146) = 0;
    M2C_FIELD(work, u16 *, 0x15E) = *(u16 *)((s8 *)&func_801C394C + 0x124 + iconOfs);
    M2C_FIELD(work, s32 *, 0x14C) = 0;
}
