/* identical to func_800128C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800D52B8[];
extern s32 D_800CFB90[];
extern u8 D_8009A3D0;
s32 func_8008A0C8(void);
void func_8008C078(s32 arg0);
void func_8008CC44(s32 arg0);
void func_8008CC30(s32 arg0);
s32 func_8008A338(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void func_80013A7C(s32 arg0);

void func_800128C4(void) {
    u32 i;
    u8 *pCd;

    pCd = D_800D52B8;
    for (i = 12; i != 0;) {
        i--;
        (pCd + i)[0x85C] = 0;
        *(u16 *)(pCd + 0x868 + i * 2) = 0;
    }
    while (func_8008A0C8() == 0) {
    }
    D_800CFB90[0] &= ~0x20;
    func_8008C078(0);
    func_8008CC44(0);
    func_8008CC30(0);
    while (func_8008A338(0xE, &D_8009A3D0, 0, -1) == 0) {
    }
    pCd[0] = 0;
    pCd[1] = 0;
    pCd[0x34] = 0;
    *(s32 *)(pCd + 0x850) = 0x78;
    func_80013A7C(1);
}
