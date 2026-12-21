/* identical to func_800528E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *gRoomWork;
s32 checkPointInBox(s32 *arg0, s16 *arg1);

/**
 * Looks up the room floor-sound box containing (posX, posZ) on the given floor and returns its
 * sound/material ID, or 0x1D when no matching box is found.
 */
u8 getFloorSoundId(s32 posX, s32 posZ, u32 floor) {
    register s16 *box;
    register u32 count;
    register u32 flags;
    s32 point[3];

    box = *(s16 **)(gRoomWork + 0x34);
    count = *box++;
    box += count * 6;
    point[0] = posX;
    point[2] = posZ;
    while (count-- > 0U) {
        box -= 6;
        flags = box[5];
        if ((flags & 0x80) == 0 && floor == (flags & 0x7F) && checkPointInBox(point, box) != 0) {
            return ((u8 *)box)[8];
        }
    }
    return 0x1D;
}
