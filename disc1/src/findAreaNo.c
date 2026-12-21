extern u8 *gCurrentRoom;

/**
 * Finds the room area containing a point. The room work area holds a table of
 * 12-byte XZ rectangles at +0x38; each rectangle is [min,max) in both axes, so
 * a point is inside when (target - min) is below (max - min) as an unsigned
 * distance. Entries are scanned backwards and the index of the first hit is
 * returned, or 0xFF when the point is outside every rectangle.
 */
u8 findAreaNo(s16 target_x, s16 target_z) {
    register u16 atari_ctr;
    register u16 atari_size;
    register u16 *atari_ptr;
    RoomAreaTable *pBlock;

    pBlock = *(RoomAreaTable **)(gCurrentRoom + 0x38);
    atari_ctr = pBlock->count;
    atari_ptr = (u16 *)pBlock + atari_ctr * 6 + 2;
    do {
        atari_ptr -= 6;
        atari_size = atari_ptr[2] - atari_ptr[0];
        atari_ctr--;
        if ((u16)(target_x - atari_ptr[0]) < atari_size) {
            atari_size = atari_ptr[3] - atari_ptr[1];
            if ((u16)(target_z - atari_ptr[1]) < atari_size) {
                return atari_ctr;
            }
        }
    } while (atari_ctr != 0);
    return 0xFF;
}
