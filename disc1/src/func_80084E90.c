extern u8 gSvMaxVoice;

u32 func_80084E90(u8 arg0) {
    if (arg0 >= 0x19 || arg0 == 0) {
        return 0xFF;
    }
    gSvMaxVoice = arg0;
    return arg0;
}
