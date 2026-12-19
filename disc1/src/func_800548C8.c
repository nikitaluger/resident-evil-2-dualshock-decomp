extern s32 gStatusFlags[];

u32 func_800548C8(u8 *pSce) {
    if (*(u8 *)(*(u8 **)(pSce + 0x1C) + 1) == 1) {
        gStatusFlags[0] &= ~0x100;
    } else {
        gStatusFlags[0] |= 0x100;
    }
    *(u8 **)(pSce + 0x1C) += 2;
    return 1;
}
