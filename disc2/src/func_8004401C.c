/* identical to func_80044044 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
void func_80045E50(u8 *arg0, s32 arg1);
void func_8006A0CC(u32 arg0, s32 arg1);

void func_8004401C(u8 *pEm) {
    D_800CFBAE[0] &= 0xFFFE;
    func_80045E50(pEm, 0);
    func_80045E50(pEm, 1);
    func_80045E50(pEm, 2);
    func_8006A0CC(*(u16 *)(pEm + 0x10E) & 0xFFF, 0);
    func_8006A0CC(*(u16 *)(pEm + 0x10E) & 0xFFF, 0);
    func_8006A0CC(*(u16 *)(pEm + 0x10E) & 0xFFF, 0);
}
