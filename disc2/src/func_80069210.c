/* identical to func_80069210 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800A3FA0[];
extern u8 D_800CFBA8;
extern u8 D_800CFBA9;
extern u8 D_800D0324[];
extern s32 D_80198008;
extern s32 D_8019800C;
extern u8 D_80011B28;
void func_80012FB8(u16 arg0, u8 *arg1, s32 arg2, u8 *arg3);
void func_800769F8(u32 *arg0, s32 arg1);
void func_80090358(s32 arg0);

void func_80069210(register u8 *pEm) {
    register u8 *Buf_top;
    u8 *pTbl;
    u32 *pBase;
    u32 unused_slot[6];
    s32 temp_a1;
    s32 temp_a2;

    (void)unused_slot;
    Buf_top = (u8 *)0x80198000;
    func_80012FB8(D_800A3FA0[pEm[8]], Buf_top, 1, &D_80011B28);
    temp_a2 = *(s32 *)Buf_top;
    pTbl = Buf_top + temp_a2;
    temp_a1 = 1;
    pEm[0x105] = temp_a1;
    pEm[0x104] = 0x17;
    pBase = (u32 *)(0x801CD414 + *(s32 *)(temp_a2 + 0x80198008));
    *(u32 *)(pEm + 0x14) = (u32)(pBase + 3);
    *(u32 *)(pEm + 0x1C) = (u32)(pBase + 10);
    D_800CFBA9 = temp_a1;
    D_800CFBA8 = 0x17;
    func_800769F8((u32 *)(Buf_top + *(s32 *)(temp_a2 + 0x8019800C)), temp_a1);
    func_80090358(0);
}
