/* identical to func_8001633C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800CE650[];
void func_800769B8(u8 *arg0, u8 *arg1, s32 arg2);
s32 func_8008F7A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8008F7E0(s32 arg0, s32 arg1);
void func_8008F984(u8 *arg0, s32 arg1);
void func_8008FA38(u8 *arg0);

void func_8001633C(void) {
    u8 *pK;
    u8 *pTpage;
    u32 i;
    u8 *p;
    u16 Vram_id;

    pK = D_800CE650;
    i = 0x32;
    pTpage = D_800CE650 + 0x1664;
    do {
        p = pK + 0x18;
        pK[0x0E] = 0;
        *(u32 *)(p + 4) = 0x808080;
        func_8008FA38(p);
        func_8008F984(p, 1);
        Vram_id = func_8008F7A4(1, 2, (pTpage[0] - 0xE) << 6, 0x100);
        *(u16 *)(p + 0x16) = Vram_id;
        Vram_id = func_8008F7E0(0, pTpage[1] + 0x1E2);
        *(u16 *)(p + 0x0E) = Vram_id;
        p[0x0C] = 0x62;
        p[0x0D] = 0xE1;
        p[0x14] = 0x7E;
        p[0x15] = 0xE1;
        p[0x1C] = 0x62;
        p[0x1D] = 0xFF;
        p[0x24] = 0x7E;
        p[0x25] = 0xFF;
        func_800769B8(p + 0x28, p, 0x28);
        pK += 0x68;
        i--;
    } while (i != 0);
}
