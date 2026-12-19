s32 getClut(s32 arg0, s32 arg1);
s32 LoadImage(s16 *arg0, s32 arg1);

s32 func_8008F628(s32 arg0, s32 arg1, s32 arg2) {
    s16 sp10[4];

    sp10[2] = 0x100;
    sp10[0] = arg1;
    sp10[1] = arg2;
    sp10[3] = 1;
    LoadImage(sp10, arg0);
    return getClut(arg1, arg2) & 0xFFFF;
}
