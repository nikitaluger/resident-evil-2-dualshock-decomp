typedef struct Sub80055AB0 {
    u8 pad0[0x38];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0x30];
    u16 a;
    u16 b;
    u16 c;
} Sub80055AB0;

typedef struct Obj80055AB0 {
    u8 pad0[0x1C];
    s32 n;
    u8 pad1[0x134];
    Sub80055AB0 *sub;
    s16 dx;
    s16 dy;
    s16 dz;
    s16 da;
    s16 db;
    s16 dc;
} Obj80055AB0;

/**
 * Applies position and rotation deltas to a sub-object and increments its update counter;
 * called through a scene object update table.
 */
s32 updateObjectTransformDelta(Obj80055AB0 *pObj) {
    Sub80055AB0 *pSub = pObj->sub;
    s32 dX, dY, dZ;

    dX = pObj->dx;
    dY = pObj->dy;
    dZ = pObj->dz;
    pSub->x += dX;
    pSub->y += dY;
    pSub->z += dZ;
    dX = pObj->da;
    dY = pObj->db;
    dZ = pObj->dc;
    pSub->a += dX;
    pSub->b += dY;
    pSub->c += dZ;
    pObj->n++;
    return 1;
}
