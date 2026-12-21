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

extern u32 gSceAotTable;
extern u8 gSceRegisteredPartCount;

/* SCE record: command data area followed by a pointer at 0x1C. */
typedef struct SceRecord {
    char pad0[0x1C];
    void *cmdPtr;
} SceRecord;

/* Command header: flag byte at offset 3. */
typedef struct SceCmdHeader {
    char pad0[3];
    u8 flag;
} SceCmdHeader;

/* Registers an SCE super-part command in the AOT table (larger 0x28 record stride):
 * reads the command index at cmdPtr[1], counts the slot when empty, stores cmdPtr + 2
 * there, sets the command's flag byte bit 0x80, and advances cmdPtr by 0x28.
 * Returns 1. */
s32 sceRegisterSuperPart(SceRecord *pRec) {
    void **tableSlot;
    void *cmdPtr;

    tableSlot = (void **) ((u8 *)&gSceAotTable + (M2C_FIELD(pRec->cmdPtr, u8 *, 1) * 4));
    if (*tableSlot == NULL) {
        gSceRegisteredPartCount += 1;
    }
    *tableSlot = pRec->cmdPtr + 2;
    cmdPtr = pRec->cmdPtr;
    ((SceCmdHeader *)cmdPtr)->flag |= 0x80;
    pRec->cmdPtr = (void *) ((u8 *)pRec->cmdPtr + 0x28);
    return 1;
}
