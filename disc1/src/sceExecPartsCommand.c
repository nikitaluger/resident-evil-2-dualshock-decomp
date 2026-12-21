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

/* SCE command work: cursor into the command stream at 0x1C, and at 0x154 the
 * work the command applies to (its 0x198 field points at the PARTS_W array). */
typedef struct {
    u8 pad00[0x1C];
    u8 *pCmd;           /* 0x1C */
    u8 pad20[0x134];
    void *pTarget;      /* 0x154 */
} SceCommandCtx;

/* One 0x10-byte "set parts" command record. */
typedef struct {
    u8 unk00;
    u8 partNo;          /* 0x01: index into the PARTS_W array */
    u16 oldX;           /* 0x02 -> part 0x38 */
    u16 oldZ;           /* 0x04 -> part 0x3C */
    u16 oldY;           /* 0x06 -> part 0x3A */
    u16 unk08;          /* 0x08 -> part 0x79 (stored as a byte) */
    u16 unk0A;          /* 0x0A -> part 0x3E */
    u16 unk0C;          /* 0x0C -> part 0x40 */
    u16 unk0E;          /* 0x0E -> part 0x42 */
} PartsSetCommand;

/* Partial PARTS_W view (0xAC bytes per part): only the fields this command
 * writes. 0x38/0x3A/0x3C are the old position; 0x3E/0x40/0x42 are unlabelled. */
typedef struct {
    u32 beFlg;          /* 0x00 */
    u8 pad04[0x34];
    s16 oldX;           /* 0x38 */
    s16 oldY;           /* 0x3A */
    s16 oldZ;           /* 0x3C */
    s16 unk3E;          /* 0x3E */
    s16 unk40;          /* 0x40 */
    s16 unk42;          /* 0x42 */
    u8 pad44[0x35];
    s8 unk79;           /* 0x79 */
    u8 pad7A[0xC];
    s16 seqId;          /* 0x86 */
    u8 pad88[0x24];     /* rest of the 0xAC-byte entry */
} PartsWorkView;

/**
 * Executes a "set parts" SCE command: it takes the 0x10-byte record at the
 * command cursor, selects one PARTS_W entry of the current target by the
 * record's part number, marks the part present (Be_flg |= 0x1062), clears its
 * sequence id, copies the record's position fields into it and moves the
 * cursor past the record.
 */
s32 sceExecPartsCommand(SceCommandCtx *pSce) {
    PartsSetCommand *pCmd;
    PartsWorkView *pPart;

    pCmd = (PartsSetCommand *) pSce->pCmd;
    pPart = &((PartsWorkView *) M2C_FIELD(pSce->pTarget, s32 *, 0x198))[pCmd->partNo];
    pPart->seqId = 0;
    pPart->beFlg |= 0x1062;
    pPart->oldX = pCmd->oldX;
    pPart->oldZ = pCmd->oldZ;
    pPart->oldY = pCmd->oldY;
    pPart->unk79 = pCmd->unk08;
    pPart->unk3E = pCmd->unk0A;
    pPart->unk40 = pCmd->unk0C;
    pPart->unk42 = pCmd->unk0E;
    pSce->pCmd = pSce->pCmd + 0x10;
    return 1;
}
