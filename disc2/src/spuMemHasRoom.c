/* identical to func_8007938C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 *sSpuMemList;

/**
 * Returns 1 if size bytes of SPU memory are free in the block list, walking (flags|size, offset)
 * entries until the end marker.
 */
s32 spuMemHasRoom(u32 size) {
    u32 flagsSize;
    s32 *entry;
    u32 kFlagUsed;
    u32 kFlagEnd;
    u32 kSizeMask;

    if (sSpuMemList == NULL) {
        return 0;
    }
    kFlagUsed = 0x80000000;
    kFlagEnd = 0x40000000;
    kSizeMask = 0x0FFFFFFF;
    entry = sSpuMemList;
    for (;;) {
        flagsSize = entry[0];
        if (flagsSize & kFlagUsed) {
            entry += 2;
            continue;
        }
        if (flagsSize & kFlagEnd) {
            break;
        }
        flagsSize &= kSizeMask;
        if (flagsSize >= size) {
            return 1;
        }
        if (size < flagsSize + entry[1]) {
            return 1;
        }
        entry += 2;
    }
    return 0;
}
