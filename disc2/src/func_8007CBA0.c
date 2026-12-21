/* identical to func_8007CBE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80079320(s32);
s32 func_800956AC(s32);
s32 func_800956EC(s32);
s32 EnterCriticalSection(void);
s32 ExitCriticalSection(void);
extern volatile s32 gSpuDmaCallback;
extern volatile s32 D_800AB214;
extern s32 D_800AB23C;
extern s32 D_800AB6A4;

void func_8007CBA0(void) {
    if (D_800AB6A4 == 1) {
        D_800AB6A4 = 0;
        EnterCriticalSection();
        gSpuDmaCallback = 0;
        D_800AB214 = 0;
        func_80079320(0);
        func_800956AC(D_800AB23C);
        func_800956EC(D_800AB23C);
        ExitCriticalSection();
    }
}
