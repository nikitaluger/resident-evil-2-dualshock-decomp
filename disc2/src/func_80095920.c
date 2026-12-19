extern void *D_800C3930;
extern s32 D_800C3938[];

s32 func_80095920(s32 arg0) {
    s32 *p = (s32 *)D_800C3930;
    s32 val;
    u32 idx;
    idx = (arg0 & 0xFFFF) << 2;
    stack_95968_mask(val, p, idx);
    p[1] = val;
    return 1;
}
