#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

s32 ComposeMatrix();
s32 ApplyMatrix();
s32 RotMatrix();
extern u8 gPartsTypeToMagRec[];
extern u8 gPartsMagTbl[];
extern s8 D_800A6E4D[];
extern u8 D_800A6E4E[];
extern u8 D_800A6E4F[];
extern u8 D_800A6E50[];

/**
 * Sets up one model part of an actor.  The actor's 0x10E field (12 bits) selects
 * a part kind; gPartsTypeToMagRec maps it to a part record (0-based) and the part is
 * located in the actor's part array at 0x198 (record stride 0xAC), with extra
 * offsets for odd actor types below 0x0A and for types 0x0E/0x41.  It flags the
 * part, stores per-kind angle/scale words from the 6-byte record, builds the
 * part's rotation matrix from the actor's facing angle and composes it with the
 * actor's matrix, then rotates a per-kind offset vector into the part's
 * auxiliary position fields.
 */
void setupActorPart(void *actor) {
    struct {
        u8 rotMat[0x20];
        s16 vx;
        s16 vy;
        s16 vz;
        s16 padV;
        u16 rx;
        u16 ry;
        u16 rz;
        u16 rw;
    } L;
    s32 partKind;
    s32 tableIndex;
    s32 partsBase;
    void *part;
    s16 *rotVec;
    s16 *partMat;
    u8 actorType;

    partKind = M2C_FIELD(actor, u16 *, 0x10E) & 0xFFF;
    if (partKind != 0) {
        partKind = gPartsTypeToMagRec[partKind];
        if (partKind != 0) {
            partKind = partKind - 1;
            actorType = M2C_FIELD(actor, u8 *, 8);
            part = M2C_FIELD(actor, s32 *, 0x198) + gPartsMagTbl[partKind * 6] * 0xAC;
            if ((actorType & 1) && (actorType < 0xA)) {
                part += 0x2B0;
            }
            actorType = M2C_FIELD(actor, u8 *, 8);
            if ((actorType == 0xE) || (actorType == 0x41)) {
                part += 0xAC;
                rotVec = part + 0x68;
            } else {
                rotVec = part + 0x68;
            }
            tableIndex = (partKind << 1) + partKind;
            tableIndex = tableIndex << 1;
            partsBase = M2C_FIELD(actor, s32 *, 0x198);
            M2C_FIELD(part, s32 *, 0) |= 0x41;
            partMat = part + 0x18;
            M2C_FIELD(part, s16 *, 0x84) = D_800A6E4D[tableIndex];
            M2C_FIELD(part, s8 *, 0x79) = 1;
            M2C_FIELD(part, s8 *, 0x7A) = 0;
            M2C_FIELD(part, s16 *, 0x86) = D_800A6E4F[tableIndex];
            M2C_FIELD(part, s16 *, 0x68) = 0;
            M2C_FIELD(part, s16 *, 0x6A) = 0;
            M2C_FIELD(part, s16 *, 0x6C) = 0;
            RotMatrix(rotVec, partMat);
            ComposeMatrix(partsBase + 0x7AC, partMat, part + 0x48);
            M2C_FIELD(part, u16 *, 0x38) = M2C_FIELD(actor, u16 *, 0x1C2);
            L.vx = 0;
            L.vy = *(u16 *)(D_800A6E50 + tableIndex) + M2C_FIELD(actor, u16 *, 0x76);
            L.vz = 0;
            RotMatrix(&L.vx, L.rotMat);
            L.vx = D_800A6E4E[tableIndex];
            L.vy = 0;
            ApplyMatrix(L.rotMat, &L.vx, &L.rx);
            M2C_FIELD(part, u16 *, 0x3A) = L.rx;
            M2C_FIELD(part, u16 *, 0x3C) = L.rz;
        }
    }
}
