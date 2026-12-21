/* identical to func_800355C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 resolveEnemyBoxCollision(void *, void *);
void calcAtdWorldPos(void *, void *);

extern void **gEnemyPtrRange;
extern void *gMotionWork[];

/**
 * Updates an enemy's ATD world position and builds a bitmask of other active enemies whose box
 * collision resolves against it.
 */
void collectEnemyBoxCollisions(void *enemy) {
    void **slot;
    void *other;
    s16 collisionMask;
    u32 collisionBit;

    calcAtdWorldPos(enemy, (u8 *)enemy + 0x38);
    *(u8 *)((u8 *)enemy + 0xD) = 0xFF;
    collisionBit = 0x8000;
    collisionMask = 0;
    for (slot = gMotionWork; slot != gEnemyPtrRange; slot++) {
        other = *slot;
        if (enemy != other && (*(u32 *)other & 1) && resolveEnemyBoxCollision(other, enemy) != 0) {
            collisionMask |= collisionBit;
        }
        collisionBit >>= 1;
    }
    *(s16 *)((u8 *)enemy + 0xE) = collisionMask;
}
