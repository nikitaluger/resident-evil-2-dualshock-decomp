extern u8 gSvVabUsed[];
void spuSetInTransfer(s32 arg0);

s16 func_800852C8(s16 arg0) {
    if ((arg0 >= 0 && arg0 < 0x11) && (gSvVabUsed[arg0] == 2)) {
        spuSetInTransfer(0);
        gSvVabUsed[arg0] = 1;
        return arg0;
    }
    return -1;
}
