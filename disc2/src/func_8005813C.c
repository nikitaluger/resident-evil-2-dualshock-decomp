/* identical to func_80058164 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800DFBC8;
s32 func_8002AE10(u32 arg0, u32 arg1);
s32 func_8002AC94(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8002ADDC(void);

u32 func_8005813C(u8 *pSce) {
    register s32 i;
    register s32 D0;
    register s32 D1;
    register s32 Ofs;
    u8 *pData;

    pData = *(u8 **)(pSce + 0x1C);
    D0 = *(s8 *)(pData + 1);
    D1 = *(s8 *)(pData + 2);
    Ofs = *(s16 *)(D_800DFBC8 + 0xA);
    func_8002AE10(0, 7);
    i = 0;
    while (i != 240) {
        func_8002AC94(i, -D0, D1, Ofs);
        i++;
    }
    func_8002ADDC();
    *(u8 **)(pSce + 0x1C) = *(u8 **)(pSce + 0x1C) + 3;
    return 1;
}
