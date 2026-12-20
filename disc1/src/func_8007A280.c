void func_800860B4(s32, s32);
void func_80086114(s32);
void func_800957A4(void);
void func_800957B4(void);
extern s32 gSeqManualTick;
extern s32 D_800ABA34;
extern u8 D_800ABA38;
extern u8 D_800ABA39;
extern u8 D_800ABA3A;

void func_8007A280(void) {
    if (gSeqManualTick == 0) {
        D_800ABA39 = 0;
        if (D_800ABA3A != 0x7F) {
            func_800957A4();
            if (D_800ABA38 != 0) {
                func_80086114(0);
                D_800ABA38 = 0;
            } else if (D_800ABA3A == 0) {
                func_800860B4(0, D_800ABA34);
                D_800ABA34 = 0;
            } else {
                func_800860B4(6, 0);
            }
            func_800957B4();
            D_800ABA3A = 0x7F;
        }
    }
}
