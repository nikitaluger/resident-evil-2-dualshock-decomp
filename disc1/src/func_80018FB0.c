void setFlagBit(s32 arg0, u32 arg1);
extern s32 gStatusFlags;
extern s16 D_800D481C[];

void func_80018FB0(void *arg0) {
    s16 *var_a0;

    if (D_800D481C[0] >= 3) {
        var_a0 = &D_800D481C[0] + 0x40;
        setFlagBit((s32) var_a0, *(u8 *) ((u8 *) arg0 + 0x1CE));
    } else if (gStatusFlags & 0x02000000) {
        var_a0 = &D_800D481C[0] + 0x40;
        setFlagBit((s32) var_a0, *(u8 *) ((u8 *) arg0 + 0x1CE));
    } else {
        var_a0 = &D_800D481C[0] + 0x30;
        setFlagBit((s32) var_a0, *(u8 *) ((u8 *) arg0 + 0x1CE));
    }
}
