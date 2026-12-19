extern s32 D_80012538;
extern void *pGpuJumpTable;
extern void (*gGpuPrintf)(s32 *arg0, s32 arg1);
extern u8 D_800B2701[];
extern u8 gDebugPrintLevel;
void func_800860E4(s32 arg0, s32 arg1);

u8 func_800901DC(s32 arg0) {
    u8 temp_s2;

    temp_s2 = D_800B2701[0];
    if (gDebugPrintLevel >= 2) {
        gGpuPrintf(&D_80012538, arg0);
    }
    if (arg0 != D_800B2701[0]) {
        (*(void (**)(s32))((u8 *)pGpuJumpTable + 0x34))(1);
        D_800B2701[0] = arg0;
        func_800860E4(2, 0);
    }
    return temp_s2;
}
