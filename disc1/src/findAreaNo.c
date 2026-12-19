extern u8 *pRoom;

u8 findAreaNo(s16 target_x, s16 target_z) {
    register u16 atari_ctr;
    register u16 atari_size;
    register u16 *atari_ptr;
    u16 *pBlock;

    pBlock = *(u16 **)(pRoom + 0x38);
    atari_ctr = *pBlock;
    atari_ptr = pBlock + atari_ctr * 6 + 2;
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
