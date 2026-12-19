/* identical to func_80065890 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80015614(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 D_800CFBB0;
extern void *D_800D7600[];
extern s32 D_800D7608;
extern u16 D_800DFA90[];

s32 func_80065868(s32 *arg0, u32 arg1) {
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
    p = &D_800D7608;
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
    dist = D_800DFA90;
    entries = D_800D7600;
    do {
        entry = *entries;
        if (*dist < arg1) {
            if (func_80015614(arg0, *(s32 *)((u8 *)entry + 0x38), *(s32 *)((u8 *)entry + 0x40), 0x400) == 0) {
                flags |= 0x10000;
            } else {
                flags |= 0x20000;
            }
            count2 += 1;
        }
        if (func_80015614(&D_800CFBB0, *(s32 *)((u8 *)entry + 0x38), *(s32 *)((u8 *)entry + 0x40), 0x400) == 0) {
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
