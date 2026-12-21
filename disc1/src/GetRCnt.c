extern s32 gRcntChannelTable;

/**
 * Reads the 16-bit value of root counter `timer` (0-2), or 0 for an out-of-range timer. This is the
 * Psy-Q libetc GetRCnt accessor: the counter registers live every 0x10 bytes from gRcntChannelTable
 * (0x1F801100).
 */
u16 GetRCnt(s32 timer) {
    s32 addr;
    addr = timer & 0xFFFF;
    if (addr >= 3) {
        return 0U;
    }
    addr <<= 4;
    addr += gRcntChannelTable + (timer & ~timer);
    return *(u16 *)addr;
}
