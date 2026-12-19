/* identical to func_8004AAB8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800CE2DC;

u8 func_8004AA90(s16 target_x, s16 target_z) {
    register u16 atari_ctr;
    register u16 atari_size;
    register u16 *atari_ptr;
    u16 *pBlock;

    pBlock = *(u16 **)(D_800CE2DC + 0x38);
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
