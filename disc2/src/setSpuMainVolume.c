/* identical to func_8007D298 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SsMVol {
    s32 mode;
    s16 left;
    s16 right;
    u8 pad[0x20];
};
void setSpuCommonAttr(struct SsMVol *arg0, s16 arg1);

/**
 * Sets the SPU main output volume for left and right channels. Scales each channel value by 0x81 and
 * applies it through the common SPU attribute setter.
 */
void setSpuMainVolume(s16 arg0, s16 arg1) {
    struct SsMVol vm;

    vm.mode = 3;
    vm.left = arg0 * 0x81;
    vm.right = arg1 * 0x81;
    setSpuCommonAttr(&vm, arg1);
}
