/* identical to func_8007526C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
struct SPRT {
    u8 tag[4];
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x;
    s16 y;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
};
extern u8 D_800CE598[];
extern u8 D_800D6B18[];
void func_8008F8D0(u32 *arg0, struct SPRT *arg1);

void func_80075224(void) {
    register struct SPRT *sp;
    register u32 *ot;
    register u32 i;
    register u32 j;

    sp = (struct SPRT *)0x80199200;
    ot = (u32 *)((D_800CE598[0] << 5) + (D_800CE598 - 0x23DC));
    i = 5;
    if (D_800CE598[0] != 0) {
        sp++;
    }
    do {
        i--;
        j = 7;
        do {
            j--;
            sp->x = j * 48;
            sp->y = i * 48;
            func_8008F8D0(ot, sp);
            sp += 2;
        } while (j != 0);
    } while (i != 0);
    func_8008F8D0(ot, (struct SPRT *)((D_800CE598[0] * 0xC) + D_800D6B18));
}
