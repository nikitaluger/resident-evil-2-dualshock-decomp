s32 Check_event_flg();
void drawItemNameGlyphs();
extern u8 D_800A9E1D[];
extern char D_800D48EC[];

void func_800693D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp;
    s32 flags;

    temp = D_800A9E1D[arg3 * 8] & 0xF;
    arg2 |= 0x4000;
    if ((temp != 0) && (Check_event_flg(&D_800D48EC, temp) != 0)) {
        drawItemNameGlyphs(arg0, arg1, arg2, temp + 0x81);
    } else {
        drawItemNameGlyphs(arg0, arg1, arg2, arg3);
    }
}
