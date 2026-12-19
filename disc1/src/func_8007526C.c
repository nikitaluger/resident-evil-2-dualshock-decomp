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
extern u8 gCbufId[];
extern u8 D_800D6B60[];
void addPrimToList(u32 *arg0, struct SPRT *arg1);

void func_8007526C(void) {
    register struct SPRT *sp;
    register u32 *ot;
    register u32 i;
    register u32 j;

    sp = (struct SPRT *)0x80199200;
    ot = (u32 *)((gCbufId[0] << 5) + (gCbufId - 0x23DC));
    i = 5;
    if (gCbufId[0] != 0) {
        sp++;
    }
    do {
        i--;
        j = 7;
        do {
            j--;
            sp->x = j * 48;
            sp->y = i * 48;
            addPrimToList(ot, sp);
            sp += 2;
        } while (j != 0);
    } while (i != 0);
    addPrimToList(ot, (struct SPRT *)((gCbufId[0] * 0xC) + D_800D6B60));
}
