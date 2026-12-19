extern s32 D_800D449C;
extern u8 D_800D424A;
s32 mojiSetMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 findItemSlotById(s32 arg0);
extern u8 gGame[];
extern s32 gSystemFlg;
extern s32 gStopFlags;
extern s8 D_800DF348;
extern s32 D_800DF38C;
extern u8 D_800E873C;

void func_80051B04(void) {
    u8 *base;
    s32 state;

    base = gGame;
    state = D_800D424A;
    switch (state) {
    case 0:
        if (findItemSlotById(0x1E) >= 0) {
            mojiSetMessage(0, 0x100, 1, 0xFF000000);
            D_800D424A = 1;
            return;
        }
        gStopFlags = D_800DF38C;
        mojiSetMessage(0, 0x100, 0, 0xFF000000);
        D_800D449C = 0;
        D_800D424A = 0;
        return;
    case 1:
        if ((D_800E873C & 0x80) == 0) {
            if ((D_800E873C & 1) == 0) {
                D_800DF348 = 1;
                gSystemFlg |= 0x40000;
            } else {
                gStopFlags = D_800DF38C;
            }
            *(s32 *)(base + 0x82B4) = 0;
            *(u8 *)(base + 0x8062) = 0;
        }
        break;
    }
}
