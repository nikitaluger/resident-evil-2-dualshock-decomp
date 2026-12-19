typedef union {
    u16 l;
    struct { u8 low; u8 h; } hi;
} WORK_LH;

extern u32 D_800CE318[];

u8 Rnd(void) {
    WORK_LH Work0;
    u16 c;

    Work0.l = D_800CE318[0];
    Work0.hi.low += (c = (D_800CE318[0] >> 7) & 0xFF);
    Work0.hi.h = c;
    D_800CE318[0] = Work0.l;
    return Work0.hi.low;
}
