extern u8 gKageWork[];
void mem_cpy(u8 *arg0, u8 *arg1, s32 arg2);
s32 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 getClut(s32 arg0, s32 arg1);
void func_8008F9CC(u8 *arg0, s32 arg1);
void setPolyFT4(u8 *arg0);

void func_8001633C(void) {
    u8 *pK;
    u8 *pTpage;
    u32 i;
    u8 *p;
    u16 Vram_id;

    pK = gKageWork;
    i = 0x32;
    pTpage = gKageWork + 0x1664;
    do {
        p = pK + 0x18;
        pK[0x0E] = 0;
        *(u32 *)(p + 4) = 0x808080;
        setPolyFT4(p);
        func_8008F9CC(p, 1);
        Vram_id = getTPage(1, 2, (pTpage[0] - 0xE) << 6, 0x100);
        *(u16 *)(p + 0x16) = Vram_id;
        Vram_id = getClut(0, pTpage[1] + 0x1E2);
        *(u16 *)(p + 0x0E) = Vram_id;
        p[0x0C] = 0x62;
        p[0x0D] = 0xE1;
        p[0x14] = 0x7E;
        p[0x15] = 0xE1;
        p[0x1C] = 0x62;
        p[0x1D] = 0xFF;
        p[0x24] = 0x7E;
        p[0x25] = 0xFF;
        mem_cpy(p + 0x28, p, 0x28);
        pK += 0x68;
        i--;
    } while (i != 0);
}
