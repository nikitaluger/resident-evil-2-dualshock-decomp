extern s32 G_pOt1[];
extern s32 D_80197038[];
extern u8 gCbufId;
void addPrimToList(s32, s32);

void func_80195370(void) {
    s32 *p1;
    s32 *p2;

    p1 = G_pOt1;
    p2 = D_80197038;
    {
        s32 m = gCbufId * 0x14 + 0x600;
        addPrimToList(p1[0] + 4, p2[0] + m);
    }
    {
        s32 m = gCbufId * 0xC + 0x628;
        addPrimToList(p1[0] + 4, p2[0] + m);
    }
}
