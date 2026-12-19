/* identical to func_8007D298 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SsMVol {
    s32 mode;
    s16 left;
    s16 right;
    u8 pad[0x20];
};
void func_8007CEBC(struct SsMVol *arg0, s16 arg1);

void func_8007D250(s16 arg0, s16 arg1) {
    struct SsMVol vm;

    vm.mode = 3;
    vm.left = arg0 * 0x81;
    vm.right = arg1 * 0x81;
    func_8007CEBC(&vm, arg1);
}
