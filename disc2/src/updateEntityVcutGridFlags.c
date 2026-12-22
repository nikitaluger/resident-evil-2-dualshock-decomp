/* identical to func_8002EF50 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 CheckPointInVcutArea(void *arg0, s32 arg1);
s32 sortTmdPolyGt4(void *arg0, void *arg1, s32 arg2, s32 arg3);
void subdivideMizuForAllActors(void *arg0, u32 arg1, u32 arg2);
extern u8 D_8009DC5C[][2];
extern u8 gMizuTypeRowOfs[];
extern u16 gMizuCellMaskRows[];
extern s32 pVcutArea;
extern u8 gDrawBufferId;

/**
 * Updates a direction-oriented grid of entity cells against the current V-cut area.
 * It initializes the grid origin from the entity facing, tests each active cell point with
 * CheckPointInVcutArea, sets or clears the cell V-cut flags, then finalizes subdivision.
 */
void updateEntityVcutGridFlags(void *entity, s32 arg1) {
    u32 row;
    u32 col;
    u32 dirQuadrant;
    u32 gridWidth;
    u32 gridDepth;
    s32 stepX;
    s32 stepZ;
    s8 *cell;
    s32 point[3];
    u16 *maskRow;

    dirQuadrant = M2C_FIELD(entity, s16 *, 0x76);
    sortTmdPolyGt4((void *)M2C_FIELD(entity, s32 *, 0x1C), (void *)(M2C_FIELD(entity, s32 *, 0x20) + gDrawBufferId * 0x34), M2C_FIELD(entity, s32 *, 0x7C), arg1);

    dirQuadrant = (dirQuadrant & 0xFFF) >> 10;
    switch (dirQuadrant) {
    case 0:
        stepX = 0x708;
        point[0] = M2C_FIELD(entity, s32 *, 0x38) + 900;
        stepZ = 0x708;
        point[2] = M2C_FIELD(entity, s32 *, 0x40) + 900;
        break;
    case 1:
        stepX = 0x708;
        point[0] = M2C_FIELD(entity, s32 *, 0x38) + 900;
        stepZ = -0x708;
        point[2] = M2C_FIELD(entity, s32 *, 0x40) - 900;
        break;
    case 2:
        stepX = -0x708;
        point[0] = M2C_FIELD(entity, s32 *, 0x38) - 900;
        stepZ = -0x708;
        point[2] = M2C_FIELD(entity, s32 *, 0x40) - 900;
        break;
    case 3:
        stepX = -0x708;
        point[0] = M2C_FIELD(entity, s32 *, 0x38) - 900;
        stepZ = 0x708;
        point[2] = M2C_FIELD(entity, s32 *, 0x40) + 900;
        break;
    }

    cell = (s8 *)M2C_FIELD(entity, s32 *, 0x20);
    cell += gDrawBufferId * 0x34;
    gridWidth = D_8009DC5C[M2C_FIELD(entity, u16 *, 0x10E)][0];
    gridDepth = D_8009DC5C[M2C_FIELD(entity, u16 *, 0x10E)][1];
    maskRow = (u16 *)((u8 *)gMizuCellMaskRows + gMizuTypeRowOfs[M2C_FIELD(entity, u16 *, 0x10E)] * 2);

    switch (dirQuadrant) {
    case 0:
    case 2:
        for (row = 0; row < gridDepth; row++) {
            for (col = 0; col < gridWidth; col++) {
                if ((*maskRow & (0x8000 >> col)) != 0) {
                    if (CheckPointInVcutArea(point, pVcutArea) != 0) {
                        M2C_FIELD(cell, s32 *, 0) |= 0x0C000000;
                    } else {
                        M2C_FIELD(cell, s32 *, 0) &= 0x00FFFFFF;
                    }
                    cell += 0x68;
                }
                point[0] += stepX;
            }
            maskRow++;
            point[2] += stepZ;
            point[0] -= gridWidth * stepX;
        }
        break;
    case 1:
    case 3:
        for (row = 0; row < gridDepth; row++) {
            for (col = 0; col < gridWidth; col++) {
                if ((*maskRow & (0x8000 >> col)) != 0) {
                    if (CheckPointInVcutArea(point, pVcutArea) != 0) {
                        M2C_FIELD(cell, s32 *, 0) |= 0x0C000000;
                    } else {
                        M2C_FIELD(cell, s32 *, 0) &= 0x00FFFFFF;
                    }
                    cell += 0x68;
                }
                point[2] += stepZ;
            }
            maskRow++;
            point[0] += stepX;
            point[2] -= gridWidth * stepZ;
        }
        break;
    }
    subdivideMizuForAllActors(entity, gridWidth, gridDepth);
}
