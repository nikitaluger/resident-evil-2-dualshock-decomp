/* identical to setupDoorModel in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK setupDoorObject(void *, u16, M2C_UNK *, void *); /* extern */
extern void *gDoor;
extern M2C_UNK g_pDoorWork;
extern M2C_UNK gCameraMatrix;

/**
 * Initializes one door actor from the next door placement record: copies the model, position, angle
 * and flags into the door work entry, picks the camera matrix (or the entry's own matrix), advances
 * the record cursor, and builds the door's GTE primitives.
 */
s32 setupDoorModel(void *doorTask) {
    M2C_UNK *matrix;
    s32 doorFlags;
    u16 doorFlagsRaw;
    void *door;
    void *record;
    s8 *doorTable;

    record = M2C_FIELD(doorTask, M2C_UNK **, 0x1C);
    doorTable = (s8 *) &g_pDoorWork;
    door = *((M2C_UNK *)(doorTable + (M2C_FIELD(record, u8 *, 1) * 4)));
    M2C_FIELD(door, u8 *, 8) = (u8) M2C_FIELD(record, u8 *, 2);
    M2C_FIELD(door, s16 *, 0x10E) = (s16) M2C_FIELD(record, u8 *, 3);
    M2C_FIELD(door, s32 *, 0) = (s32) M2C_FIELD(record, u8 *, 4);
    M2C_FIELD(door, u16 *, 0x146) = (u16) M2C_FIELD(record, u8 *, 5);
    doorFlagsRaw = M2C_FIELD(record, u16 *, 6);
    M2C_FIELD(door, u16 *, 0x144) = doorFlagsRaw;
    M2C_FIELD(door, s32 *, 0x10) = (s32) M2C_FIELD(record, s16 *, 8);
    M2C_FIELD(door, s32 *, 0x38) = (s32) M2C_FIELD(record, s16 *, 0xA);
    M2C_FIELD(door, s32 *, 0x3C) = (s32) M2C_FIELD(record, s16 *, 0xC);
    M2C_FIELD(door, s32 *, 0x40) = (s32) M2C_FIELD(record, s16 *, 0xE);
    M2C_FIELD(door, u16 *, 0x74) = (u16) M2C_FIELD(record, u16 *, 0x10);
    M2C_FIELD(door, u16 *, 0x76) = (u16) M2C_FIELD(record, u16 *, 0x12);
    doorFlags = doorFlagsRaw & 0xFFFF;
    M2C_FIELD(door, u16 *, 0x78) = (u16) M2C_FIELD(record, u16 *, 0x14);
    if (doorFlags & 0x10) {
        matrix = *(s32 *)(doorTable + ((doorFlags & 0xF) * 4)) + 0x54;
    } else {
        matrix = &gCameraMatrix;
    }
    M2C_FIELD(door, M2C_UNK **, 0x80) = matrix;
    if (doorFlags & 0x800) {
        M2C_FIELD(gDoor, s16 *, 0x248) = 1;
    }
    M2C_FIELD(doorTask, M2C_UNK **, 0x1C) = (void *) (record + 0x16);
    setupDoorObject(door, M2C_FIELD(door, u16 *, 0x146), doorTable, doorTask);
    return 1;
}



