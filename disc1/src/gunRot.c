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

M2C_UNK RotMatrix(void *, void *, s32);         /* extern */
extern M2C_UNK gunRotAngleTable;

/* Partial view of the actor whose gun is animated. */
typedef struct {
    u8 pad00[8];
    u8 id;              /* 0x08: character id; 0x0E uses the other gun part */
    u8 pad09[0x105];
    u16 type;           /* 0x10E: low 12 bits select the pose */
    u8 pad110[0x88];
    void *pSinParts;    /* 0x198: base of the 0xAC-byte PARTS_W array */
} GunOwner;

/* Partial view of one PARTS_W entry (0xAC bytes): the direction angles, the
 * rotation matrix and the gun-rotation keyframe cursor. */
typedef struct {
    u8 pad00[0x18];
    s32 matrix[8];      /* 0x18: rotation matrix rebuilt by RotMatrix */
    u8 pad38[0x30];
    s16 dirX;           /* 0x68 */
    s16 dirY;           /* 0x6A */
    s16 dirZ;           /* 0x6C: angle stepped by the animation */
    u8 pad6E[0xC];
    s8 seqIndex;        /* 0x7A: cursor into the angle table gunRotAngleTable */
    u8 pad7B[0xB];
    s16 seqId;          /* 0x86: 0xFF once the sequence has finished */
} GunPart;

/**
 * Steps the gun aim animation for one frame. When the actor is in pose 9-11 it
 * advances the keyframe cursor of gun part 20 (part 17 for character 0xE),
 * loads the next direction-Z angle from gunRotAngleTable and rebuilds the part's
 * rotation matrix. A 0x8000 table entry ends the sequence and resets the angle.
 */
void gunRot(GunOwner *pOwner) {
    GunPart *pPart;
    s32 partsBase;
    u16 angle;

    if ((u32) ((pOwner->type & 0xFFF) - 9) < 3U) {
        partsBase = (s32) pOwner->pSinParts;
        pPart = (GunPart *) (partsBase + 0xD70);
        if (pOwner->id == 0xE) {
            pPart = (GunPart *) (partsBase + 0xB6C);
        }
        if (pPart->seqId != 0xFF) {
            angle = ((u16 *) &gunRotAngleTable)[pPart->seqIndex];
            pPart->dirZ = angle;
            if ((angle & 0xFFFF) == 0x8000) {
                pPart->dirZ = 0;
                pPart->seqId = 0xFF;
                return;
            }
            pPart->seqIndex = (s8) ((u8) pPart->seqIndex + 1);
            RotMatrix(&pPart->dirX, pPart->matrix, partsBase);
        }
    }
}
