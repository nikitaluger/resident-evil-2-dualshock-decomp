/* identical to func_800864E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800ABC04[];
extern u16 D_800ABC30;
extern u16 *D_800ACC90;

void func_800957EC(s32 arg0, s32 *arg1);
void func_8009580C(s32 arg0, s32 arg1);

s32 func_80086498(s32 arg0, s32 arg1) {
    s32 *base = (s32 *)((u32)D_800ABC04 + (arg0 & ~arg0));
    s32 *entry = (s32 *)((arg0 << 2) + (int)base);
    s32 old = *entry;
    if (arg1 != old && ((u16 *)base)[-2] != 0) {
        u16 *p = D_800ACC90;
        u16 val = *p;
        s32 s3;
        *p = 0;
        s3 = val;
        if (arg1 != 0) {
            s3 |= 1 << arg0;
            *entry = arg1;
            ((u16 *)base)[0x16] |= 1 << arg0;
        } else {
            *entry = 0;
            s3 &= ~(1 << arg0);
            D_800ABC30 &= ~(1 << arg0);
        }
        if (arg0 == 0) {
            s32 z = (arg1 == 0);
            func_800957EC(z, base);
            func_8009580C(3, z);
        }
        if (arg0 == 4) {
            func_8009580C(0, arg1 == 0);
        }
        if (arg0 == 5) {
            func_8009580C(1, arg1 == 0);
        }
        if (arg0 == 6) {
            func_8009580C(2, arg1 == 0);
        }
        *D_800ACC90 = s3;
    }
    return old;
}
