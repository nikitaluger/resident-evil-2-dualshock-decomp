extern u8 gSvVabUsed[];
extern u16 D_800EADE8;
extern s32 gSvVabStartAddr[];
void func_80084F44(s32 arg0);

void SsVabClose(s16 arg0) {
    if ((arg0 >= 0 && arg0 < 0x10) && (gSvVabUsed[arg0] == 1)) {
        func_80084F44(gSvVabStartAddr[arg0]);
        gSvVabUsed[arg0] = 0;
        D_800EADE8 -= 1;
    }
}
