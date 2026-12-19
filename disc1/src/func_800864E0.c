extern s32 D_800ABC48[];
extern u16 D_800ABC74;
extern u16 *gIntMaskPtr;

void func_80095834(s32 arg0, s32 *arg1);
void func_80095854(s32 arg0, s32 arg1);

s32 func_800864E0(s32 arg0, s32 arg1) {
    s32 *base = (s32 *)((u32)D_800ABC48 + (arg0 & ~arg0));
    s32 *entry = (s32 *)((arg0 << 2) + (int)base);
    s32 old = *entry;
    if (arg1 != old && ((u16 *)base)[-2] != 0) {
        u16 *p = gIntMaskPtr;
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
            D_800ABC74 &= ~(1 << arg0);
        }
        if (arg0 == 0) {
            s32 z = (arg1 == 0);
            func_80095834(z, base);
            func_80095854(3, z);
        }
        if (arg0 == 4) {
            func_80095854(0, arg1 == 0);
        }
        if (arg0 == 5) {
            func_80095854(1, arg1 == 0);
        }
        if (arg0 == 6) {
            func_80095854(2, arg1 == 0);
        }
        *gIntMaskPtr = s3;
    }
    return old;
}
