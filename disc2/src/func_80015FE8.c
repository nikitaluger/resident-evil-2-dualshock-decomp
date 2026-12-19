/* identical to func_80015FE8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef union {
    u16 l;
    struct { u8 low; u8 h; } hi;
} WORK_LH;

extern u32 D_800CE2D0[];

u8 func_80015FE8(void) {
    WORK_LH Work0;
    u16 c;

    Work0.l = D_800CE2D0[0];
    Work0.hi.low += (c = (D_800CE2D0[0] >> 7) & 0xFF);
    Work0.hi.h = c;
    D_800CE2D0[0] = Work0.l;
    return Work0.hi.low;
}
