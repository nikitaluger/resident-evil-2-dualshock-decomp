extern u8 D_80012568[];
extern u8 gDebugPrintLevel[];
extern u8 *pGpuJumpTable;
extern s32 (*gGpuPrintf)(u8 *, s32);
void fillBytes(u8 *arg0, s32 arg1, s32 arg2);

void func_80090304(s32 arg0) {
    register u8 *p = gDebugPrintLevel;
    u8 *q;
    s32 mode;

    if (*p >= 2) {
        gGpuPrintf(D_80012568, arg0);
    }
    q = p + 0x6A;
    if (arg0 == 0) {
        fillBytes(q, -1, 0x14);
    }
    register u8 *fp = pGpuJumpTable;
    mode = 0x03000001;
    if (arg0 != 0) {
        mode = 0x03000000;
    }
    (*(void (**)(s32))(fp + 0x10))(mode);
}
