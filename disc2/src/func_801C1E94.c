/* adapted from similar verified C in func_801C1E94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern u8 D_801C394C[];
extern u8 D_801C3B50[];
extern u8 *D_800CFDCC;
extern s8 D_801C4314;
extern u8 D_801C4317;

void func_801C1E94(void) {
    u32 i;
    s8 *st;
    u8 *t1;
    u8 *base;
    u8 *t2;

    i = 0;
    st = &D_801C4314;
    t1 = D_801C394C + 0xDC;
    base = D_800CFDCC;
    t2 = D_801C3B50 - 0xE8;
    base += 0x146;
    for (; i < 4; i++) {
        u8 *r = base + i * 0x248;
        u16 tmp16;
        u32 p;
        u32 q;
        p = *st * 16;
        p += (u32)t1;
        *(u32 *)(r + 0xAE) = *(u32 *)(p + i * 4);
        q = *st * 8;
        q += (u32)t2;
        tmp16 = *(u16 *)(q + i * 2);
        *(u16 *)r = 0;
        *(u16 *)(r + 0x18) = tmp16;
    }
    {
        u8 *q = &D_801C4317;
        u8 v = *q;
        ((u8 *)D_801C3B50)[0x42] = 0;
        *q = v | 1;
    }
}
