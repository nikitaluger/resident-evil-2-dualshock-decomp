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

void cullMirrorParts(void *); /* matched callee */
M2C_UNK setupEntityPartsMatrices(void *, s32, s32, void *);    /* extern */
M2C_UNK copyAidaMirrorParts(void *);                      /* extern */
s32 checkMirrorCutPlane(s32, u8, s32);                    /* extern */
extern void *gCurrentRoom;
extern u8 gMirrorFlag;
extern s16 gCutNo;

typedef struct { s32 w[8]; } Blk32;
extern Blk32 GsWSMATRIX;
extern Blk32 gMirrorWsMatrix;

/**
 * Draws an entity's reflection: when the mirror is active (flag 2) or the mirror cut plane is crossed,
 * it copies the entity's parts into the mirrored joint array, swaps in the mirror world-screen matrix,
 * culls the mirrored parts against the cut plane, rebuilds their matrices, then restores the original
 * matrix and joint array.
 */
void drawMirrorEntityParts(void *work) {
    volatile s32 m[8];
    Blk32 savedWsMatrix;
    s32 savedJointArray;
    volatile s32 M_cut[8];

    if ((gMirrorFlag == 2) || (checkMirrorCutPlane(M2C_FIELD(gCurrentRoom, s32 *, 0x24) + (gCutNo << 5), gMirrorFlag, work + 0x38) & 0xFF)) {
        copyAidaMirrorParts(work);
        savedJointArray = M2C_FIELD(work, s32 *, 0x198);
        M2C_FIELD(work, s32 *, 0x198) = (s32) M2C_FIELD(work, s32 *, 0x1A4);
        savedWsMatrix = GsWSMATRIX;
        GsWSMATRIX = gMirrorWsMatrix;
        cullMirrorParts(work);
        setupEntityPartsMatrices(work, M2C_FIELD(work, s32 *, 0x198), M2C_FIELD(work, s32 *, 0), work + 0x38);
        GsWSMATRIX = savedWsMatrix;
        M2C_FIELD(work, s32 *, 0x198) = savedJointArray;
    }
}
