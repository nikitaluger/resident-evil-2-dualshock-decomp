/* identical to func_8006A994 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Id;
    u8 Num;
    u8 Size;
    u8 pad;
} ITEM_WORK;

typedef struct {
    u8 pad0[0x211C];
    u16 Padd1;
    u8 pad211E[0x2128 - 0x211E];
    s32 Key_trg;
    u8 pad212C[0x398C - 0x212C];
    s32 System_flg;
    u8 pad3990[0x84C4 - 0x3990];
    u8 Max_item_num;
    u8 pad84C5[0x8854 - 0x84C5];
    ITEM_WORK Item_work[10];
} GLOBAL;

typedef struct {
    u8 Main_rtn;
    u8 Sub_rtn0;
    u8 Sub_rtn1;
    u8 Sub_rtn2;
    u8 Sub_rtn3;
    u8 Sub_rtn4;
    u8 Sub_rtn5;
    u8 Sub_rtn6;
    u8 Equip_item_no;
    u8 pad9;
    u8 Equip_item_id;
    u8 padB;
    u8 Icursol_main;
    u8 field_D;
    u8 Mcursol0;
    u8 Mcursol1;
    u8 pad10[0x16 - 0x10];
    u8 Exit_flg;
    u8 pad17[0x48 - 0x17];
    u16 field_48;
} STATUS;

extern GLOBAL D_800CC1A0;
extern STATUS D_800D5BA8;
extern s32 D_800CFB2C;
extern s32 D_800CE2C8;
extern u8 D_800D5BBE;
extern u8 D_800D5BA9;
extern u8 D_800C3B88;
extern u8 D_800D480C;

void func_8005BA00(s32 arg0, s32 arg1);
void func_800693D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800745C8(s32 arg0, s32 arg1);
void func_80074840(s32 arg0);
void func_80073308(s32 arg0);
void func_800772C4(void *arg0, s32 arg1);
void func_800772EC(void *arg0, s32 arg1);
s32 func_80077318(void *arg0, s32 arg1);
void func_8006B310(void);
void func_8006C268(void);
void func_8006AFB4(void);

void func_8006A94C(void) {
    STATUS *pSt;
    GLOBAL *pG;
    u32 c_old;

    pSt = &D_800D5BA8;
    pG = &D_800CC1A0;

    switch (pSt->Sub_rtn1) {
    case 0: {
        u32 cur;
        c_old = pSt->Icursol_main;
        pSt->Exit_flg = 1;
        if (D_800CFB2C < 0) {
            if ((pG->Padd1 & 0x2000) != 0) {
                cur = pSt->Icursol_main;
                if ((u8)cur < pG->Max_item_num - 1) {
                    if (pG->Item_work[(u8)cur].Size == 1) {
                        pSt->Icursol_main = cur + 1;
                    }
                    pSt->Icursol_main++;
                }
            }
            if ((pG->Padd1 & 0x8000) != 0) {
                u32 cur;
                cur = pSt->Icursol_main;
                if (((u8)cur != 0) && ((u8)cur != 10)) {
                    if (pG->Item_work[(u8)cur].Size == 2) {
                        if ((u8)cur == 1) {
                            pSt->Icursol_main = cur + 1;
                        } else {
                            pSt->Icursol_main = cur - 1;
                        }
                    }
                    pSt->Icursol_main--;
                }
            }
            if ((pG->Padd1 & 0x4000) != 0) {
                cur = pSt->Icursol_main;
                if ((u8)cur < pG->Max_item_num - 2) {
                    pSt->Icursol_main = cur + 2;
                } else if ((u8)cur == 10) {
                    pSt->Icursol_main = 1;
                }
            }
            if ((pG->Padd1 & 0x1000) != 0) {
                cur = pSt->Icursol_main;
                if ((u8)cur == 10) {
                    pSt->Sub_rtn0 = 2;
                    func_8005BA00(0x04050000, 0);
                    goto fin;
                } else if ((u8)cur < 2) {
                    pSt->Icursol_main = 10;
                } else {
                    pSt->Icursol_main = cur - 2;
                }
            }
            if (c_old != pSt->Icursol_main) {
                func_8005BA00(0x04040000, 0);
            }
        }
        if ((pG->Key_trg & 0x1000) != 0) {
            if (pG->Item_work[pSt->Icursol_main].Id != 0) {
                D_800C3B88 = 0;
                if (pG->Item_work[pSt->Icursol_main].Id < 0x14) {
                    if (pG->Item_work[pSt->Icursol_main].Id == 4) {
u32 __repair_branch_cur_0;

                        __repair_branch_cur_0 = func_80077318(&D_800D480C, 0x7E);
                        __repair_branch_cur_0 = (__repair_branch_cur_0 != 0);
                        func_800745C8((__repair_branch_cur_0 << 1) | 1, 1);
                        D_800C3B88 = 1;
                    } else {
                        func_800745C8(1, 0);
                    }
                } else {
                    func_800745C8(0, 0);
                }
                func_8005BA00(0x04060000, 0);
                pSt->Sub_rtn1 = 3;
                pSt->Sub_rtn2 = 0;
                pSt->field_48 += 0x41;
                goto fin;
            }
        }
        if ((pG->Key_trg & 0x2000) != 0) {
            func_8005BA00(0x04050000, 0);
            pSt->Sub_rtn0 = 2;
            goto fin;
        }
        if (((D_800CE2C8 & 0x4000) != 0) && (D_800D5BBE == 1)) {
            func_8005BA00(0x04050000, 0);
            D_800D5BA9 = 0;
        }
    fin:
        func_800693D0(0x10, 0xAF, 2, pG->Item_work[pSt->Icursol_main].Id);
        break;
    }
    case 1: {
        pSt->Exit_flg = 1;
        if (D_800CFB2C < 0) {
            if (D_800C3B88 != 0) {
                if ((pG->Padd1 & 0x4000) != 0) {
                    if (pSt->Mcursol1 != 0) {
                        pSt->Mcursol1--;
                    } else {
                        pSt->Mcursol1 = 3;
                    }
                }
                if ((pG->Padd1 & 0x1000) != 0) {
                    if (pSt->Mcursol1 == 3) {
                        pSt->Mcursol1 = 0;
                    } else {
                        pSt->Mcursol1++;
                    }
                }
            } else {
                if ((pG->Padd1 & 0x4000) != 0) {
                    if (pSt->Mcursol1 == 1) {
                        pSt->Mcursol1 = 3;
                    } else {
                        pSt->Mcursol1--;
                    }
                }
                if ((pG->Padd1 & 0x1000) != 0) {
                    if (pSt->Mcursol1 == 3) {
                        pSt->Mcursol1 = 1;
                    } else {
                        pSt->Mcursol1++;
                    }
                }
            }
            if ((pG->Padd1 & 0x5000) != 0) {
                func_8005BA00(0x04040000, 0);
            }
        }
        if ((pG->Key_trg & 0x1000) != 0) {
            pSt->Sub_rtn1 = 2;
            pSt->Sub_rtn3 = 0;
            pSt->Sub_rtn2 = pSt->Mcursol1;
            pSt->field_D = pSt->Icursol_main;
            func_8005BA00(0x04060000, 0);
        } else if ((pG->Key_trg & 0x2000) != 0) {
            pSt->Sub_rtn1 = 4;
            pSt->Sub_rtn2 = 0;
            func_8005BA00(0x04050000, 0);
        }
        func_80074840(D_800C3B88);
        break;
    }
    case 2: {
        func_80074840(D_800C3B88);
        switch (pSt->Sub_rtn2) {
        case 0: {
            u8 *p;
            s32 t;
            p = &D_800D480C;
            if (func_80077318(p, 0x7E) != 0) {
                func_800772EC(p, 0x7E);
                t = 0;
            } else {
                func_800772C4(p, 0x7E);
                t = 2;
            }
            func_800745C8(t | 1, 1);
            pSt->Mcursol1 = 0;
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
            break;
        }
        case 1:
            func_8006B310();
            break;
        case 2:
            func_8006C268();
            break;
        case 3:
            func_8006AFB4();
            break;
        }
        break;
    }
    case 3: {
        u32 t;
        t = pSt->Sub_rtn2;
        pSt->Sub_rtn2 = t + 1;
        if (t >= 4) {
            pSt->Sub_rtn1 = 1;
            pSt->Sub_rtn2 = 0;
        }
        pSt->field_48 -= 0xD;
        func_80074840(D_800C3B88);
        }
        break;
    case 4: {
        u32 t;
        t = pSt->Sub_rtn2;
        pSt->Sub_rtn2 = t + 1;
        if (t >= 4) {
            pSt->Sub_rtn1 = 0;
            pSt->Sub_rtn2 = 0;
        }
        pSt->field_48 += 0xD;
        func_80074840(D_800C3B88);
        }
        break;
    }
    func_80073308(pG->Item_work[pSt->Icursol_main].Size);
}
