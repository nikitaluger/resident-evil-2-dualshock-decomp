extern s32 G_pOt1[];
extern s32 D_80197038[];
extern u8 gCbufId;
void addPrimToList(s32, s32);
void func_80195370(void);

void func_801952D8(void) {
    s32 *p1;
    s32 *p2;

    p1 = G_pOt1;
    p2 = D_80197038;
    addPrimToList(p1[0] + 4, (s32)((char *)p2[0] + ((gCbufId * 0x14) + 0x740)));
    addPrimToList(p1[0] + 4, (s32)((char *)p2[0] + ((gCbufId * 0xC) + 0x768)));
    func_80195370();
}
