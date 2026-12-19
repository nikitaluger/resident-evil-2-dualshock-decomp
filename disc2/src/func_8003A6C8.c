/* identical to func_8003A6AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern u8 *D_800EA1F4;

void func_8003A6C8(s32 Be_flg) {
    u8 *pCom;
    u8 *pCon;
    u8 *pCol;
    u8 *pSp;
    u8 *pEnd;
    u16 Uv;
    u8 Cl;
    u8 Cy;
    u8 Cur;

    pCom = D_800EA1F4;
    pCon = pCom + 4;
    pCol = pCom + 0x16C;
    pSp = pCom + 0x34F;
    pEnd = pCom + 0x19CF;

    do {
        Uv = *pCon++ - 0x20;
        Uv = ((Uv / 32) * 10 << 8) | ((Uv % 32) << 3);

        *(s32 *)(pSp - 0xB) = 0xA0008;
        Cl = *pCol++;
        *(s32 *)(pSp - 7) = Uv + ((Cl + 0x7B40) << 16);

        *(s8 *)pSp = Be_flg;
        pSp += 0x10;
    } while (pSp < pEnd);

    *(s16 *)(pCom + 0x320) = (pCom[0] << 3) + 0x10;
    Cy = pCom[1];
    *(s16 *)(pCom + 0x322) = Cy * 10 + 0x15;
    Cur = pCom[0x2D5];
    pCom[0x2D5] = (Cur + 1) & 0x1F;
    *(s16 *)(pCom + 0x32A) = pCom[0x2D7] + 0x7B40;
    if (Be_flg != 0) {
        pCom[0x32F] = pCom[0x2D5] & 0x10;
    } else {
        pCom[0x32F] = 0;
    }
    pCom[0x33F] = Be_flg;
}
