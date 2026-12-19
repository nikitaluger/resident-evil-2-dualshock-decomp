struct SsMVol {
    s32 mode;
    s16 left;
    s16 right;
    u8 pad[0x20];
};
void SpuSetCommonAttr(struct SsMVol *arg0, s16 arg1);

void func_8007D298(s16 arg0, s16 arg1) {
    struct SsMVol vm;

    vm.mode = 3;
    vm.left = arg0 * 0x81;
    vm.right = arg1 * 0x81;
    SpuSetCommonAttr(&vm, arg1);
}
