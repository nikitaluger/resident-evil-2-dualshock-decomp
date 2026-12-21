typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos3D;

typedef struct {
    u32 Be_flg;
    u8 pad04[0x80];
    s32 posX; /* 0x84 */
    s32 posY; /* 0x88 */
    s32 posZ; /* 0x8C */
    u8 pad90[0x8];
    s16 yOffset; /* 0x98 */
    u16 radius; /* 0x9A */
    u8 pad9C[2];
    u16 halfHeight; /* 0x9E */
    s16 offsetX; /* 0xA0 */
    s16 offsetZ; /* 0xA2 */
} EnemyCollision;

s32 isqrt(s32, s32);

/**
 * Cylinder overlap test between two enemies.  It rejects pairs flagged as
 * inactive (bit 2) or not both solid (bit 0x1000), then checks the horizontal
 * circles (sum of radii against the X/Z distance) and the vertical extents
 * around the shared reference position.  Returns 1 when they overlap.
 */
s32 checkEnemyOverlap(Pos3D *pos, EnemyCollision *pSelf, EnemyCollision *pOther) {
    u32 selfFlags;
    u32 otherFlags;
    s32 radiusSum;
    s32 dx;
    s32 dz;
    s32 dxPlusSum;
    u32 diameter;

    selfFlags = pSelf->Be_flg;
    otherFlags = pOther->Be_flg;
    if (!((selfFlags | otherFlags) & 2)) {
        if (!(selfFlags & otherFlags & 0x1000)) {
            radiusSum = pSelf->radius + pOther->radius;
            dx = pOther->posX - (pos->x + pSelf->offsetX);
            dz = pOther->posZ - (pos->z + pSelf->offsetZ);
            dxPlusSum = dx + radiusSum;
            diameter = radiusSum * 2;
            if (diameter >= (u32)dxPlusSum) {
                if (diameter >= (u32)(dz + radiusSum)) {
                    if ((radiusSum - isqrt((dx * dx) + (dz * dz), dx)) > 0) {
                        s32 dyRange;
                        s32 dy;

                        dyRange = pOther->halfHeight + pSelf->halfHeight;
                        dy = pOther->posY - (pos->y + pSelf->yOffset);
                        if (-dyRange < dy) {
                            if (dy < dyRange) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
