/* identical to func_8004AAB8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gRoomWork;

/**
 * Returns the room area index that contains the given X/Z point, or 0xFF if none.
 *
 * Scans the room's area rectangles from the room-work block and checks whether the
 * point falls inside an axis-aligned X/Z bounds entry.
 */
u8 getAreaNoAt(s16 targetX, s16 targetZ) {
    register u16 areaIndex;
    register u16 extent;
    register u16 *entry;
    u16 *areaTable;

    areaTable = *(u16 **)(gRoomWork + 0x38);
    areaIndex = *areaTable;
    entry = areaTable + areaIndex * 6 + 2;
    do {
        entry -= 6;
        extent = entry[2] - entry[0];
        areaIndex--;
        if ((u16)(targetX - entry[0]) < extent) {
            extent = entry[3] - entry[1];
            if ((u16)(targetZ - entry[1]) < extent) {
                return areaIndex;
            }
        }
    } while (areaIndex != 0);
    return 0xFF;
}
