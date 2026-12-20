extern u8 gSvVabUsed[];
extern s32 gSvVabStartAddr[];
extern s32 gSvVabTotalSize[];
void SpuSetTransferMode(s32 arg0);
s32 spuSetTransferAddr(s32 arg0);
s32 func_80085B2C(s32 arg0, u32 arg1);
void spuSetInTransfer(s32 arg0);

s16 SsVabTransBody(s32 arg0, s16 arg1) {
    s32 temp_s1;
    s32 temp_s0;

    if ((arg1 >= 0) && (arg1 < 0x11)) {
        if (gSvVabUsed[arg1] == 2) {
            temp_s1 = arg1 * 4;
            temp_s0 = *(s32 *)((u8 *)gSvVabStartAddr + temp_s1);
            SpuSetTransferMode(0);
            spuSetTransferAddr(temp_s0);
            func_80085B2C(arg0, *(s32 *)((u8 *)gSvVabTotalSize + temp_s1));
            gSvVabUsed[arg1] = 1;
            return arg1;
        }
    }
    spuSetInTransfer(0);
    return -1;
}
