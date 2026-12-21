/* identical to func_80065890 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 getTurnDirection(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 gPlayerWork;
extern void *gNearestEnemy[];
extern s32 gNearestEnemy2;
extern u16 gNearestEnemyDist[];

/**
 * evaluateEnemyTurnDirection: Evaluates turn-direction state for nearest enemies relative to a reference
 * point and the player; returns a small encoded state value describing how many enemies face toward/away
 * from the target within range.
 */
s32 evaluateEnemyTurnDirection(s32 *refPos, u32 distLimit) {
    s32 *p;
    s32 i;
    u32 flags;
    u32 count;
    u32 count2;
    u16 *dist;
    void **entries;
    void *entry;

    flags = 0;
    count = 0;
    i = 3;
    p = &gNearestEnemy2;
    do {
        if (*p != 0) {
            count += 1;
        }
        i -= 1;
        p -= 1;
    } while (i != 0);
    count2 = 0;
    i = count - 1;
    if (count == 0) {
        return 0;
    }
    dist = gNearestEnemyDist;
    entries = gNearestEnemy;
    do {
        entry = *entries;
        if (*dist < distLimit) {
            if (getTurnDirection(refPos, *(s32 *)((u8 *)entry + 0x38), *(s32 *)((u8 *)entry + 0x40), 0x400) == 0) {
                flags |= 0x10000;
            } else {
                flags |= 0x20000;
            }
            count2 += 1;
        }
        if (getTurnDirection(&gPlayerWork, *(s32 *)((u8 *)entry + 0x38), *(s32 *)((u8 *)entry + 0x40), 0x400) == 0) {
            flags |= 1;
        } else {
            flags |= 2;
        }
        dist += 1;
        entries += 1;
    } while (i-- != 0);
    if (count == 0) {
        return 0;
    } else {
        if ((flags & 0xFFFF0000) != 0) {
            if (count2 >= 2) {
                return (flags >> 15) + 3;
            }
            return (flags >> 15) - 1;
        }
        if (count >= 2) {
            return flags * 2 + 4;
        }
        return flags * 2;
    }
    return 0;
}
