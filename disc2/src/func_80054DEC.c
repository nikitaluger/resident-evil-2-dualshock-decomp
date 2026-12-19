/* identical to func_80054E14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 Be_flg;
    u8 pad04[0x141];
    u8 Free0;
    u8 pad146[0x1F8 - 0x146];
} OB_MODEL;

typedef struct {
    u8 pad00[0x413C];
    OB_MODEL Ob_model[1];
} GLOBAL_T;

s32 func_80077318(u8 *pFlg, u32 No);
void func_800772C4(s32 *pFlg, u32 No);
s32 func_80015FE8(void);
u32 func_8005349C(s16 Stage_no, s16 Room_no);

extern s32 D_800A78A4;
extern s32 D_800A790C;
extern s32 D_800A7914;
extern s32 D_800A7918;
extern u8 D_800CC1A0[];

s32 func_80054DEC(void *pSce) {
    register u32 D0;
    register u32 Flg_no;
    register u32 Om_no;
    register s32 *A0;
    register s32 *A1;
    register u32 Rate;
    register u8 *pData;
    register GLOBAL_T *pG;
    s16 Svec[4];

    pG = (GLOBAL_T *)D_800CC1A0;
    pData = *(u8 **)((u8 *)pSce + 0x1C);

    Flg_no = *(u16 *)(pData + 0x12);
    Om_no = pData[0x14];
    *(u8 **)((u8 *)pSce + 0x1C) = pData + 0x18;

    D0 = pData[1];
    if (*(void **)((u8 *)pG + 0x2370 + D0 * 4) == 0) {
        (*(u8 *)((u8 *)pG + 0x8048))++;
    }
    *(void **)((u8 *)pG + 0x2370 + D0 * 4) = pData + 2;

    if (*(s16 *)((u8 *)pG + 0x8634) >= 4) {
        A0 = D_800A790C;
        A1 = D_800A7918;
    } else {
        A0 = D_800A78A4;
        A1 = D_800A7914;
    }

    if (!func_80077318((u8 *)pG + 0x8724, func_8005349C(*(s16 *)((u8 *)pG + 0x8634), *(s16 *)((u8 *)pG + 0x8636)))) {
        Rate = pData[0x16];
        if ((u32)((func_80015FE8() * 100) / 256) < Rate) {
            func_800772C4(A1, Flg_no);
        } else {
            func_800772C4(A0, Flg_no);
        }
    }

    if (func_80077318((u8 *)A0, Flg_no)) {
        *(u8 *)(*(void **)((u8 *)pG + 0x2370 + D0 * 4)) = 0;
        if (Om_no < 0x20) {
            pG->Ob_model[Om_no].Be_flg = 0x80000000;
            pG->Ob_model[Om_no].Free0 = 0;
        }
    } else if (Om_no < 0x20) {
        D0 = pData[0x15];
        pG->Ob_model[Om_no].Free0 = D0;
        if (D0 & 2) {
            pG->Ob_model[Om_no].Be_flg = 0x80000000;
        }
    }
    return 1;
}
