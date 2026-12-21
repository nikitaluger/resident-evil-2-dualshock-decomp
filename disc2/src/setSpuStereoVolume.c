/* identical to func_8007D2E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SsRVol {
    s32 mode;
    u8 pad0[4];
    s16 left;
    s16 right;
    u8 pad1[12];
};
void writeSpuVolumeRegisters(struct SsRVol *arg0);

/* Converts 0..127 left/right volume to SPU fixed-point (0x7FFF/127 scale) and writes the SPU volume registers via writeSpuVolumeRegisters. */ void setSpuStereoVolume(s16 arg0, s16 arg1) {
    struct SsRVol sp10;

    sp10.mode = 6;
    sp10.left = (arg0 * 0x7FFF) / 127;
    sp10.right = (arg1 * 0x7FFF) / 127;
    writeSpuVolumeRegisters(&sp10);
}
