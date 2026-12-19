/* identical to func_8007D2E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SsRVol {
    s32 mode;
    u8 pad0[4];
    s16 left;
    s16 right;
    u8 pad1[12];
};
void func_8007D328(struct SsRVol *arg0);

void func_8007D2A0(s16 arg0, s16 arg1) {
    struct SsRVol sp10;

    sp10.mode = 6;
    sp10.left = (arg0 * 0x7FFF) / 127;
    sp10.right = (arg1 * 0x7FFF) / 127;
    func_8007D328(&sp10);
}
