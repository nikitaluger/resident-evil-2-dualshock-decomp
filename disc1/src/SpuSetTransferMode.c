extern s32 spuTransferLock;
extern s32 D_800AB288;

void SpuSetTransferMode(s32 arg0) {
    s32 var_v0;

    switch (arg0) {
    case 0:
        var_v0 = 0;
        break;
    case 1:
        var_v0 = 1;
        break;
    default:
        var_v0 = 0;
        break;
    }
    D_800AB288 = arg0;
    spuTransferLock = var_v0;
}
