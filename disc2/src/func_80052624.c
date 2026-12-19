/* identical to func_8005264C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *D_800CE2DC;
extern void *D_800CE2EC;
extern s32 D_800CFB90;
extern s16 D_800CFCBC;
extern s16 D_800CFD06[];
extern struct { void * value; } D_800CFDD0;
extern u8 D_800D02DC[];

void func_80051060(void *, s32, s32);

void func_80052624(void) {
    s16 *p;
    s16 **q;
    u8 *s;
    u8 *end;

    p = D_800CFD06;
    if (*p >= 0) {
        D_800CFCBC = 0;
        if (D_800CFB90 & 0x200000) {
            func_80051060(p - 0xAB, 1, 0x10);
        }
        func_80051060(p - 0xAB, 1, 0);
        q = (s16 **)(p + 0x67);
        while ((void *)q != D_800CE2EC) {
            p = *q;
            do { if (*(s32 *)p & 1) {
                *(s16 *)((u8 *)p + 0x10C) = 0;
                func_80051060(p, 2, 0);
            } } while (0);
            q++;
        }
        s = D_800D02DC;
        end = ((u8 *)D_800CE2DC)[2] * 0x1F8 + s;
        if (s < end) {
            do {
                if (*(s32 *)s & 1) {
                    *(s16 *)(s + 0x10C) = 0;
                    func_80051060(s, 4, 0);
                }
                s += 0x1F8;
            } while (s < end);
        }
        if (*(s32 *)D_800CFDD0.value & 1) {
            *(s16 *)((u8 *)D_800CFDD0.value + 0x10C) = 0;
            func_80051060(D_800CFDD0.value, 8, 0);
        }
    }
}
