void func_80079368(s32);
s32 func_800956F4(s32);
s32 func_80095734(s32);
s32 func_800957A4(void);
s32 func_800957B4(void);
extern volatile s32 spuTransferSaved;
extern volatile s32 D_800AB258;
extern s32 D_800AB280;
extern s32 D_800AB6E8;

void func_8007CBE8(void) {
    if (D_800AB6E8 == 1) {
        D_800AB6E8 = 0;
        func_800957A4();
        spuTransferSaved = 0;
        D_800AB258 = 0;
        func_80079368(0);
        func_800956F4(D_800AB280);
        func_80095734(D_800AB280);
        func_800957B4();
    }
}
