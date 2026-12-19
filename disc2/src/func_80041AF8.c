/* identical to func_80041B20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[8];
    s16 Jyo_ue;
    s16 Jyo_ge;
    s16 Tyu_ue;
    s16 Tyu_ge;
    s16 Ge_ue;
    s16 Ge_ge;
} ATTACK_WEAPON_EM;

s32 func_80041AF8(ATTACK_WEAPON_EM *pAwe, u8 Ck_flg, s32 *pMax, s32 *pMin) {
    u32 Mode_no;
    s32 Sa;

    Mode_no = 0;
    while (!(Ck_flg & 1)) {
        Ck_flg >>= 1;
        Mode_no++;
    }
    switch (Mode_no) {
    case 0:
        Sa = (pAwe->Ge_ue - pAwe->Ge_ge) / 3;
        *pMax = pAwe->Ge_ue - Sa * 2;
        *pMin = pAwe->Ge_ge - Sa * 2;
        break;
    case 1:
        Sa = (pAwe->Ge_ue - pAwe->Ge_ge) / 3;
        *pMax = pAwe->Ge_ue - Sa;
        *pMin = pAwe->Ge_ge - Sa;
        break;
    case 2:
        Sa = (pAwe->Ge_ue - pAwe->Ge_ge) / 3;
        *pMax = pAwe->Ge_ue;
        *pMin = pAwe->Ge_ge;
        break;
    case 3:
        Sa = (pAwe->Tyu_ue - pAwe->Tyu_ge) / 3;
        *pMax = pAwe->Tyu_ue;
        *pMin = pAwe->Tyu_ge;
        break;
    case 4:
        Sa = (pAwe->Jyo_ue - pAwe->Jyo_ge) / 3;
        *pMax = pAwe->Jyo_ue;
        *pMin = pAwe->Jyo_ge;
        break;
    case 5:
        Sa = (pAwe->Jyo_ue - pAwe->Jyo_ge) / 3;
        *pMax = pAwe->Jyo_ue + Sa;
        *pMin = pAwe->Jyo_ge + Sa;
        break;
    case 6:
        Sa = (pAwe->Jyo_ue - pAwe->Jyo_ge) / 3;
        *pMax = pAwe->Jyo_ue + Sa * 2;
        *pMin = pAwe->Jyo_ge + Sa * 2;
        break;
    }
    return Sa;
}
