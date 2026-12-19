/* identical to func_8005D12C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8005FE44(void *);
s32 func_80060090(void *);

void func_8005D104(void *arg0) {
    u8 *p = (u8 *)arg0;
    u8 *w;
    s32 a, b, c, d, t;
    u16 flags;

    flags = *(u16 *)(p + 0x10E);
    if (flags & 0x800) {
        w = *(u8 **)(p + 0x198);
        *(u16 *)(p + 0x10E) = flags & 0xF7FF;
        a = *(s32 *)(w + 0xA1C);
        b = *(s32 *)(w + 0xA24);
        c = *(s32 *)(w + 0xA20);
        d = *(s32 *)(w + 0xA28);
        t = *(s32 *)(w + 0x76C);
        *(s32 *)(w + 0xA1C) = t;
        t = *(s32 *)(w + 0x774);
        *(s32 *)(w + 0xA24) = t;
        t = *(s32 *)(w + 0x770);
        *(s32 *)(w + 0xA20) = t;
        t = *(s32 *)(w + 0x778);
        *(s32 *)(w + 0x764) = 1;
        *(s32 *)(w + 0xA14) = 0;
        *(s32 *)(w + 0x76C) = a;
        *(s32 *)(w + 0x774) = b;
        *(s32 *)(w + 0x770) = c;
        *(s32 *)(w + 0x778) = d;
        *(s32 *)(w + 0xA28) = t;
    }
    func_8005FE44(arg0);
    func_80060090(arg0);
}
