extern s32 *gSpuMemList;

/* Scans the SPU memory record list (8-byte records: addr|size) for a free block large enough for `size`. Returns 1 if a hole of at least `size` bytes exists, else 0. Bit 0x80000000 marks a free block; bit 0x40000000 marks list end. */ s32 spuMemHasRoom(u32 size) {
    u32 recAddr;
    s32 *rec;
    u32 freeBit;
    u32 endBit;
    u32 addrMask;

    if (gSpuMemList == NULL) {
        return 0;
    }
    freeBit = 0x80000000;
    endBit = 0x40000000;
    addrMask = 0x0FFFFFFF;
    rec = gSpuMemList;
    for (;;) {
        recAddr = rec[0];
        if (recAddr & freeBit) {
            rec += 2;
            continue;
        }
        if (recAddr & endBit) {
            break;
        }
        recAddr &= addrMask;
        if (recAddr >= size) {
            return 1;
        }
        if (size < recAddr + rec[1]) {
            return 1;
        }
        rec += 2;
    }
    return 0;
}
