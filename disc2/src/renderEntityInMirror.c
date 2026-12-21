/* identical to func_8002EAF8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

void processMirrorPartVisibility(void *); /* matched callee */
M2C_UNK transformEntityParts(void *, s32, s32, void *);    /* extern */
M2C_UNK copyJointParts(void *);                      /* extern */
s32 CheckMirrorVisible(s32, u8, s32);                    /* extern */
extern void *gRoomWork;
extern u8 gMirrorMode;
extern s16 gViewIndex;

typedef struct { s32 w[8]; } Blk32;
extern Blk32 gCameraMatrix;
extern Blk32 gMirrorCameraMatrix;

/* Renders an entity reflected in a mirror: when the mirror is active, swaps to the mirror camera matrix and shadow part records, processes per-part mirror visibility, transforms and draws reflected parts, then restores the live camera matrix and parts pointer */ void renderEntityInMirror(void *entity) {
    volatile s32 mirrorMat[8];
    Blk32 savedMatrix;
    s32 savedParts;
    volatile s32 mirrorCutMat[8];

    if ((gMirrorMode == 2) || (CheckMirrorVisible(M2C_FIELD(gRoomWork, s32 *, 0x24) + (gViewIndex << 5), gMirrorMode, entity + 0x38) & 0xFF)) {
        copyJointParts(entity);
        savedParts = M2C_FIELD(entity, s32 *, 0x198);
        M2C_FIELD(entity, s32 *, 0x198) = (s32) M2C_FIELD(entity, s32 *, 0x1A4);
        savedMatrix = gCameraMatrix;
        gCameraMatrix = gMirrorCameraMatrix;
        processMirrorPartVisibility(entity);
        transformEntityParts(entity, M2C_FIELD(entity, s32 *, 0x198), M2C_FIELD(entity, s32 *, 0), entity + 0x38);
        gCameraMatrix = savedMatrix;
        M2C_FIELD(entity, s32 *, 0x198) = savedParts;
    }
}
