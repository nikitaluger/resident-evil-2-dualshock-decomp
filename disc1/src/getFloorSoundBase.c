extern u8 *gCurrentRoom;
s32 isPointInBoxXZ(s32 *arg0, s16 *arg1);

/**
 * Looks up the room floor record that contains the given X/Z point on the requested floor level and
 * returns its sound-base byte (0x1D when nothing matches). Walks the floor records backwards, skipping
 * records flagged out of play.
 */
u8 getFloorSoundBase(s32 check_x, s32 check_z, u32 nfloor) {
    register s16 *pFloor;
    register u32 floorCount;
    register u32 floorAttr;
    s32 point[3];

    pFloor = *(s16 **)(gCurrentRoom + 0x34);
    floorCount = *pFloor++;
    pFloor += floorCount * 6;
    point[0] = check_x;
    point[2] = check_z;
    while (floorCount-- > 0U) {
        pFloor -= 6;
        floorAttr = pFloor[5];
        if ((floorAttr & 0x80) == 0 && nfloor == (floorAttr & 0x7F) && isPointInBoxXZ(point, pFloor) != 0) {
            return ((u8 *)pFloor)[8];
        }
    }
    return 0x1D;
}
