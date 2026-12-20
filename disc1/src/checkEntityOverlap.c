typedef struct {
    s32 x;
    s32 y;
    s32 z;
} WorldPos;

/* Partial view of an enemy work record: hit-box position, radii and flags. */
typedef struct {
    u32 Be_flg;
    u8 pad04[0x80];
    s32 posX;     /* 0x84 */
    s32 posY;     /* 0x88 */
    s32 posZ;     /* 0x8C */
    u8 pad90[0x8];
    s16 yCenter;  /* 0x98: vertical centre offset from the reference position */
    u16 xzRadius; /* 0x9A: horizontal radius */
    u8 pad9C[2];
    u16 yRadius;  /* 0x9E: vertical half-extent */
    s16 hitOfsX;  /* 0xA0: X offset from the reference position */
    s16 hitOfsZ;  /* 0xA2: Z offset from the reference position */
} EntityBox;

s32 SquareRoot0(s32, s32);

/**
 * Tests whether two entities' hit boxes overlap around a reference position.
 * Entities that are inactive (bit 1) or both flagged 0x1000 are rejected up
 * front; the rest get a cheap XZ box check with the summed radii, a circle
 * test via SquareRoot0, and finally a vertical slab test. Returns 1 on
 * overlap, 0 otherwise.
 */
s32 checkEntityOverlap(WorldPos *pos, EntityBox *ref, EntityBox *other) {
    u32 flagsRef;
    u32 flagsOther;
    s32 radiusSum;
    s32 deltaX;
    s32 deltaZ;
    s32 xSpan;
    u32 diameter;

    flagsRef = ref->Be_flg;
    flagsOther = other->Be_flg;
    if (!((flagsRef | flagsOther) & 2)) {
        if (!(flagsRef & flagsOther & 0x1000)) {
            radiusSum = ref->xzRadius + other->xzRadius;
            deltaX = other->posX - (pos->x + ref->hitOfsX);
            deltaZ = other->posZ - (pos->z + ref->hitOfsZ);
            xSpan = deltaX + radiusSum;
            diameter = radiusSum * 2;
            if (diameter >= (u32)xSpan) {
                if (diameter >= (u32)(deltaZ + radiusSum)) {
                    if ((radiusSum - SquareRoot0((deltaX * deltaX) + (deltaZ * deltaZ), deltaX)) > 0) {
                        s32 yRange;
                        s32 deltaY;

                        yRange = other->yRadius + ref->yRadius;
                        deltaY = other->posY - (pos->y + ref->yCenter);
                        if (-yRange < deltaY) {
                            if (deltaY < yRange) {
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
