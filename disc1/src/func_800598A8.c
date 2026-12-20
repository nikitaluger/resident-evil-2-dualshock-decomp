extern char gBgmChannel[];
extern u8 Cur_bgm_no;
extern u8 Cur_sub_bgm_no;
extern s32 D_800EADE4;
extern s32 RoomVbSize;

void func_800598A8(void) {
    s32 k;

    RoomVbSize = 0;
    D_800EADE4 = 0;
    Cur_sub_bgm_no = 0xFF;
    Cur_bgm_no = 0xFF;
    k = 3;
    do {
        k--;
        *(s32 *)(gBgmChannel + (k * 8)) = -0x100;
        *(s32 *)(gBgmChannel + (k * 8) + 4) = 0x6E006E;
    } while (k != 0);
}
