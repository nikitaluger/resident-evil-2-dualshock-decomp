/* identical to func_801C22F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8005BA00(u32 arg0, u32 arg1);
extern struct S801C431C {
    u8 f00;
    u8 f01;
    u8 pad02;
    u8 f03;
    u8 f04[0x8C];
    u8 f90[0x8C];
    u8 f11C;
    u8 f11D;
    u8 pad11E[2];
    void *f120;
    u8 *f124;
} *D_801C431C;

u32 func_801C22F4(u32 arg0, u8 *arg1, u32 *arg2) {
    u8 *pBuf;
    u8 Ret_flg;
    struct S801C431C *pCom = D_801C431C;

    if (*arg2 != 0) {
        return 0;
    }
    if (pCom->f120 != arg1) {
        pCom->f120 = arg1;
        pCom->f124 = arg1;
        pCom->f11C = 1;
    }
    if (--pCom->f11C != 0) {
        return 0;
    }
    pCom->f11C = (u8)arg0;
    Ret_flg = 0;
    while (*pCom->f124 != 0) {
        switch (*pCom->f124) {
        case 0x5D:
            pCom->f00 = 0;
            pCom->f01++;
            break;
        case 0x5B:
            pCom->f11C = (*++pCom->f124 - 0x30) * 100;
            pCom->f11C += (*++pCom->f124 - 0x30) * 10;
            pCom->f11C += *++pCom->f124 - 0x30;
            pCom->f124++;
            return 0;
        case 0x7C:
            pCom->f11D = *++pCom->f124 - 0x30;
            break;
        default:
            Ret_flg = 1;
            pBuf = (u8 *)pCom + 4 + pCom->f01 * 0x14 + pCom->f00;
            *pBuf = *pCom->f124;
            pBuf = (u8 *)pCom + 0x90 + pCom->f01 * 0x14 + pCom->f00;
            *pBuf = pCom->f11D;
            pCom->f03 = 0x10;
            pCom->f00++;
            break;
        }
        if (pCom->f00 >= 0x14) {
            pCom->f00 = 0;
            pCom->f01++;
        }
        func_8005BA00(0x04100000, 0);
        pCom->f124++;
        if ((arg0 != 0) && (Ret_flg != 0)) {
            return 0;
        }
    }
    pCom->f120 = NULL;
    *arg2 = 1;
    return 1;
}
