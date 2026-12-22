extern char gBgmChannel[];
extern u8 Cur_bgm_no;
extern u8 Cur_sub_bgm_no;
extern s32 gBgmVabSize;
extern s32 RoomVbSize;

/**
 * Resets BGM playback: clears the room VAB size and the loaded BGM VAB id, marks the current main and
 * sub BGM numbers as none (0xFF), and reinitializes the three 8-byte BGM channel slots (first word
 * -0x100, second word 0x6E006E).
 */
void sndResetBgm(void) {
    s32 k;

    RoomVbSize = 0;
    gBgmVabSize = 0;
    Cur_sub_bgm_no = 0xFF;
    Cur_bgm_no = 0xFF;
    k = 3;
    do {
        k--;
        *(s32 *)(gBgmChannel + (k * 8)) = -0x100;
        *(s32 *)(gBgmChannel + (k * 8) + 4) = 0x6E006E;
    } while (k != 0);
}
