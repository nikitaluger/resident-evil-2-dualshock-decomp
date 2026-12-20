extern u8 *spuRegs;
extern u32 gSpuKeyOnMirror;

s32 spuGetVoiceState(u32 arg0) {
    s32 var_a1;
    s32 var_v1;
    u16 status;

    var_a1 = -1;
    for (var_v1 = 0; var_v1 < 0x18; var_v1++) {
        if (arg0 & (1 << var_v1)) {
            var_a1 = var_v1;
            break;
        }
    }
    if (var_a1 == -1) {
        return -1;
    }
    status = *(u16 *)(spuRegs + ((var_a1 << 4) + 0xC));
    if (gSpuKeyOnMirror & (1 << var_a1)) {
        if (status != 0) {
            return 1;
        }
        return 3;
    }
    return (status != 0) * 2;
}
