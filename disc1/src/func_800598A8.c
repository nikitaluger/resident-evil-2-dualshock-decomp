extern char D_800D75C0[];
extern u8 D_800D7856;
extern u8 D_800D7857;
extern s32 D_800EADE4;
extern s32 RoomVbSize;

void func_800598A8(void) {
    s32 k;

    RoomVbSize = 0;
    D_800EADE4 = 0;
    D_800D7857 = 0xFF;
    D_800D7856 = 0xFF;
    k = 3;
    do {
        k--;
        *(s32 *)(D_800D75C0 + (k * 8)) = -0x100;
        *(s32 *)(D_800D75C0 + (k * 8) + 4) = 0x6E006E;
    } while (k != 0);
}
