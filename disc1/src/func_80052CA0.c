extern s32 gSystemFlg;
extern s32 D_800D8CB8[];
extern s16 D_800D4826;
s32 Rnd(void);

void func_80052CA0(void) {
    u32 D0;
    u32 D1;

    if (gSystemFlg & 0x01000000) {
        D0 = Rnd();
    } else {
        D1 = D_800D8CB8[0] << 1;
        D0 = ((D_800D8CB8[0] + (D1 >> 16)) & 0xFFFF) + (D1 & 0xFFFF0000);
        D_800D8CB8[0] = D0;
    }
    D_800D4826 = D0;
}
