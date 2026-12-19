void LoadImage(s16 *, s32);
void DrawSync(s32);

void func_80069C40(u32 arg0, u32 arg1, s32 arg2) {
    s16 sp10[4];
    u32 q;

    sp10[2] = 0x14;
    sp10[3] = 0x1E;
    q = arg0 / 3;
    sp10[0] = (((arg0 % 3) * 0x28 - 0x80) >> 1) + 0x200;
    sp10[1] = q * 0x1E + 0x100;
    LoadImage(sp10, arg2);
    DrawSync(0);
    if (arg1 != 0x13 && arg1 - 0xE < 6) {
        q = (arg0 + 1) / 3;
        sp10[0] = ((((arg0 + 1) % 3) * 0x28 - 0x80) >> 1) + 0x200;
        sp10[1] = q * 0x1E + 0x100;
        LoadImage(sp10, arg2);
        DrawSync(0);
        LoadImage(sp10, arg2 + 0x19320);
        DrawSync(0);
    }
}
