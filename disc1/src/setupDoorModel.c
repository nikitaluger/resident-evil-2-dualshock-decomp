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

M2C_UNK buildDoorModelPrims(void *, u16, M2C_UNK *, void *); /* extern */
extern void *pDoor;
extern M2C_UNK gDoorWork;
extern M2C_UNK GsWSMATRIX;

/**
 * Consumes one 0x16-byte door data record from the task's cursor: fills the matching door work entry
 * (model id, flags, positions, UVs), selects its matrix (a door animation matrix or the world screen
 * matrix), advances the cursor and builds the door model primitives. Returns 1.
 */
s32 setupDoorModel(void *pTask) {
    M2C_UNK *pMatrix;
    s32 flags;
    u16 recFlags;
    void *pWork;
    void *pRec;
    s8 *pDwork;

    pRec = M2C_FIELD(pTask, M2C_UNK **, 0x1C);
    pDwork = (s8 *) &gDoorWork;
    pWork = *((M2C_UNK *)(pDwork + (M2C_FIELD(pRec, u8 *, 1) * 4)));
    M2C_FIELD(pWork, u8 *, 8) = (u8) M2C_FIELD(pRec, u8 *, 2);
    M2C_FIELD(pWork, s16 *, 0x10E) = (s16) M2C_FIELD(pRec, u8 *, 3);
    M2C_FIELD(pWork, s32 *, 0) = (s32) M2C_FIELD(pRec, u8 *, 4);
    M2C_FIELD(pWork, u16 *, 0x146) = (u16) M2C_FIELD(pRec, u8 *, 5);
    recFlags = M2C_FIELD(pRec, u16 *, 6);
    M2C_FIELD(pWork, u16 *, 0x144) = recFlags;
    M2C_FIELD(pWork, s32 *, 0x10) = (s32) M2C_FIELD(pRec, s16 *, 8);
    M2C_FIELD(pWork, s32 *, 0x38) = (s32) M2C_FIELD(pRec, s16 *, 0xA);
    M2C_FIELD(pWork, s32 *, 0x3C) = (s32) M2C_FIELD(pRec, s16 *, 0xC);
    M2C_FIELD(pWork, s32 *, 0x40) = (s32) M2C_FIELD(pRec, s16 *, 0xE);
    M2C_FIELD(pWork, u16 *, 0x74) = (u16) M2C_FIELD(pRec, u16 *, 0x10);
    M2C_FIELD(pWork, u16 *, 0x76) = (u16) M2C_FIELD(pRec, u16 *, 0x12);
    flags = recFlags & 0xFFFF;
    M2C_FIELD(pWork, u16 *, 0x78) = (u16) M2C_FIELD(pRec, u16 *, 0x14);
    if (flags & 0x10) {
        pMatrix = *(s32 *)(pDwork + ((flags & 0xF) * 4)) + 0x54;
    } else {
        pMatrix = &GsWSMATRIX;
    }
    M2C_FIELD(pWork, M2C_UNK **, 0x80) = pMatrix;
    if (flags & 0x800) {
        M2C_FIELD(pDoor, s16 *, 0x248) = 1;
    }
    M2C_FIELD(pTask, M2C_UNK **, 0x1C) = (void *) (pRec + 0x16);
    buildDoorModelPrims(pWork, M2C_FIELD(pWork, u16 *, 0x146), pDwork, pTask);
    return 1;
}



