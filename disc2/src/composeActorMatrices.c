/* identical to composeActorMatrices in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

M2C_UNK blendJointVertexNormals(void *, s32, M2C_UNK *);      /* extern */
M2C_UNK ComposeMatrix(s32, s32, s32);               /* extern */
M2C_UNK RotMatrix(s32, s32);                    /* extern */
M2C_UNK drawActorPartsModel(void *);                      /* extern */
extern M2C_UNK gJointVertexTable0;
extern M2C_UNK gJointVertexTable1;
extern M2C_UNK gJointVertexTable2;
extern M2C_UNK gJointVertexTable3;
extern M2C_UNK gJointVertexTable4;

/* Composes an actor's pose and part matrices via RotMatrix/ComposeMatrix, blends joint vertex normals for five joint tables, then finalizes with drawActorPartsModel. */ void composeActorMatrices(void *actor) {
    volatile u64 scratch[4];
    s32 partBase;
    s32 matrixPtr1;
    s32 matrixPtr3;
    s32 matrixPtr2;

    matrixPtr1 = actor + 0x24;
    partBase = M2C_FIELD(actor, s32 *, 0x198);
    RotMatrix(actor + 0x74, matrixPtr1);
    matrixPtr2 = partBase + 0x48;
    ComposeMatrix(matrixPtr1, partBase + 0x18, matrixPtr2);
    matrixPtr3 = partBase + 0xF4;
    ComposeMatrix(matrixPtr2, partBase + 0xC4, matrixPtr3);
    ComposeMatrix(matrixPtr3, partBase + 0x170, partBase + 0x1A0);
    ComposeMatrix(matrixPtr3, partBase + 0x374, partBase + 0x3A4);
    ComposeMatrix(matrixPtr2, partBase + 0x624, partBase + 0x654);
    ComposeMatrix(matrixPtr2, partBase + 0x828, partBase + 0x858);
    blendJointVertexNormals(actor, partBase, &gJointVertexTable0);
    blendJointVertexNormals(actor, partBase, &gJointVertexTable1);
    blendJointVertexNormals(actor, partBase, &gJointVertexTable2);
    blendJointVertexNormals(actor, partBase, &gJointVertexTable3);
    blendJointVertexNormals(actor, partBase, &gJointVertexTable4);
    drawActorPartsModel(actor);
}
