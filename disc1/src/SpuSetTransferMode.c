extern s32 spuTransferLock;
extern s32 gSpuTransferMode;

/* Sets the SPU transfer mode (0 or 1) into gSpuTransferMode and updates spuTransferLock from the same mode value; any other mode sets both to 0. */ void SpuSetTransferMode(s32 mode) {
    s32 lockValue;

    switch (mode) {
    case 0:
        lockValue = 0;
        break;
    case 1:
        lockValue = 1;
        break;
    default:
        lockValue = 0;
        break;
    }
    gSpuTransferMode = mode;
    spuTransferLock = lockValue;
}
