#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

s32 CompM();
s32 ApplyMatrixSV();
s32 RotMatrix();
extern u8 gPlMagTypeTbl[];
extern u8 gPlMagTbl[];
extern s8 D_800A6E91[];
extern u8 D_800A6E92[];
extern u8 D_800A6E93[];
extern u8 D_800A6E94[];

/**
 * Sets up one part of the model held in the player's hand. A 12-bit id in the owner's field 0x10E
 * selects a record in gPlMagTbl; the record's first byte picks the part slot in the owner's part
 * array, and the remaining bytes supply the part's rotation, scale and offset. The function
 * initialises the part's flags, rotation matrix, compound matrix and rotated scale vector.
 */
void initPlayerHandItem(void *arg0) {
    struct {
        u8 sp10[0x20];
        s16 sp30;
        s16 sp32;
        s16 sp34;
        s16 pad34;
        u16 sp38;
        u16 sp3A;
        u16 sp3C;
        u16 sp3E;
    } L;
    s32 tblIdx;
    s32 recOfs;
    s32 baseMatrix;
    void *part;
    s16 *rotSrc;
    s16 *partMatrix;
    u8 kind;

    tblIdx = M2C_FIELD(arg0, u16 *, 0x10E) & 0xFFF;
    if (tblIdx != 0) {
        tblIdx = gPlMagTypeTbl[tblIdx];
        if (tblIdx != 0) {
            tblIdx = tblIdx - 1;
            kind = M2C_FIELD(arg0, u8 *, 8);
            part = M2C_FIELD(arg0, s32 *, 0x198) + gPlMagTbl[tblIdx * 6] * 0xAC;
            if ((kind & 1) && (kind < 0xA)) {
                part += 0x2B0;
            }
            kind = M2C_FIELD(arg0, u8 *, 8);
            if ((kind == 0xE) || (kind == 0x41)) {
                part += 0xAC;
                rotSrc = part + 0x68;
            } else {
                rotSrc = part + 0x68;
            }
            recOfs = (tblIdx << 1) + tblIdx;
            recOfs = recOfs << 1;
            baseMatrix = M2C_FIELD(arg0, s32 *, 0x198);
            M2C_FIELD(part, s32 *, 0) |= 0x41;
            partMatrix = part + 0x18;
            M2C_FIELD(part, s16 *, 0x84) = D_800A6E91[recOfs];
            M2C_FIELD(part, s8 *, 0x79) = 1;
            M2C_FIELD(part, s8 *, 0x7A) = 0;
            M2C_FIELD(part, s16 *, 0x86) = D_800A6E93[recOfs];
            M2C_FIELD(part, s16 *, 0x68) = 0;
            M2C_FIELD(part, s16 *, 0x6A) = 0;
            M2C_FIELD(part, s16 *, 0x6C) = 0;
            RotMatrix(rotSrc, partMatrix);
            CompM(baseMatrix + 0x7AC, partMatrix, part + 0x48);
            M2C_FIELD(part, u16 *, 0x38) = M2C_FIELD(arg0, u16 *, 0x1C2);
            L.sp30 = 0;
            L.sp32 = *(u16 *)(D_800A6E94 + recOfs) + M2C_FIELD(arg0, u16 *, 0x76);
            L.sp34 = 0;
            RotMatrix(&L.sp30, L.sp10);
            L.sp30 = D_800A6E92[recOfs];
            L.sp32 = 0;
            ApplyMatrixSV(L.sp10, &L.sp30, &L.sp38);
            M2C_FIELD(part, u16 *, 0x3A) = L.sp38;
            M2C_FIELD(part, u16 *, 0x3C) = L.sp3C;
        }
    }
}
