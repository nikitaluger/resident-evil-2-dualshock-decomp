s32 getTurnDirection(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 gPlayerWork;
extern void *pNearEnemy0[];
extern s32 pNearEnemy2;
extern u16 gNearEnemyDist[];

s32 func_80065890(s32 *arg0, u32 arg1) {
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
    p = &pNearEnemy2;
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
    dist = gNearEnemyDist;
    entries = pNearEnemy0;
    do {
        entry = *entries;
        if (*dist < arg1) {
            if (getTurnDirection(arg0, *(s32 *)((u8 *)entry + 0x38), *(s32 *)((u8 *)entry + 0x40), 0x400) == 0) {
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
