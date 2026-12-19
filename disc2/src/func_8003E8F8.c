/* identical to func_8003E8DC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
typedef struct {
    s32 Be_flg;
    unsigned char pad04[1];
    unsigned char unk_05;
    unsigned char unk_06;
    unsigned char Routine_3;
    unsigned char unk_08;
    unsigned char unk_09;
    unsigned char pad0A[0x3C - 0x0A];
    s32 pos_y;
    unsigned char pad40[0x76 - 0x40];
    u16 Cdir_y;
    unsigned char pad78[0x106 - 0x78];
    unsigned char nFloor;
    unsigned char pad107[0x10C - 0x107];
    s16 field_10C;
    unsigned char pad10E[0x144 - 0x10E];
    s16 Spd_x;
    unsigned char pad146[0x14C - 0x146];
    union {
        s32 word;
        unsigned char bytes[4];
    } at14C;
    unsigned char pad150[0x178 - 0x150];
    u32 *p178;
    unsigned char pad17C[4];
    s32 field_180;
    s32 field_184;
    unsigned char pad188[0x190 - 0x188];
    s32 field_190;
    s32 field_194;
    unsigned char pad198[0x1C2 - 0x198];
    u16 field_1C2;
    unsigned char pad1C4[0x1D3 - 0x1C4];
    unsigned char field_1D3;
    unsigned char pad1D4[0x1E4 - 0x1D4];
    void *pOn_om;
} ENEMY_WORK_3E8DC;

void func_800152C8(void *arg0, s32 arg1);
unsigned char func_80015FE8(void);
unsigned int func_8002959C(unsigned char *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3);
void func_80038834(ENEMY_WORK_3E8DC *pEm, ENEMY_WORK_3E8DC *pOm, unsigned int Id, unsigned int Spd);
void func_80042A84(void *arg0);
s32 func_8005C018(s32 arg0, s32 arg1, void *arg2);

extern ENEMY_WORK_3E8DC D_800CFBB0;
extern s32 D_800CFB90[];

void func_8003E8F8(ENEMY_WORK_3E8DC *pEm) {
    u16 dirTemp;

    switch (pEm->Routine_3) {
    case 0:
        pEm->Routine_3 = 1;
        pEm->at14C.bytes[0] = 6;
        if (pEm->unk_06 & 2) {
            pEm->at14C.bytes[0] = 7;
        }
        pEm->at14C.bytes[2] = 7;
        pEm->at14C.bytes[1] = 0;
        pEm->at14C.word = 0x70000;
        pEm->Spd_x = 0x32;
        D_800CFB90[0] |= 0x40;
        pEm->Be_flg |= 4;
    case 1:
        func_8002959C((unsigned char *)pEm, pEm->field_180, pEm->field_184, 0x200);
        dirTemp = pEm->Cdir_y;
        if (dirTemp & 0x200) {
            pEm->Cdir_y = dirTemp + ((dirTemp >> 2) & 0xFF);
        } else {
            pEm->Cdir_y = dirTemp - ((dirTemp >> 2) & 0xFF);
        }
        if ((pEm->Cdir_y & 0x3E0) == 0) {
            pEm->Cdir_y &= 0xFF00;
            pEm->Routine_3 = 2;
            if (pEm->unk_06 & 2) {
                pEm->unk_05 = 9;
                pEm->Routine_3 = 0;
            }
        }
        return;
    case 2:
        pEm->Routine_3 = 3;
        pEm->at14C.bytes[0] = 6;
        pEm->at14C.bytes[2] = 3;
    case 3:
        if (pEm->pOn_om != NULL) {
            func_80038834(&D_800CFBB0, pEm->pOn_om, pEm->unk_09 << 8, 4);
        }
        if (pEm->at14C.bytes[1] == 0x11) {
            s32 beFlg;
            u16 nf;
            u16 fd;
            nf = pEm->nFloor + 1;
            fd = pEm->field_1D3 | 0x80;
            beFlg = pEm->Be_flg | 8;
            pEm->field_1D3 = fd;
            pEm->nFloor = nf;
            pEm->Be_flg = beFlg;
        }
        if (pEm->unk_08 != 0xF) {
            if (pEm->at14C.bytes[1] == 0x1D) {
                pEm->Spd_x = 0x3E8;
                func_800152C8(pEm, 0);
                pEm->pos_y -= 0x708;
                pEm->field_1C2 -= 0x708;
            }
            if (pEm->at14C.bytes[1] == 0x31) {
                pEm->field_1D3 &= 0x7F;
                pEm->Be_flg &= ~4;
                pEm->Be_flg &= ~8;
            }
        } else {
            if (pEm->at14C.bytes[1] == 0x39) {
                if (func_80015FE8() & 3) {
                    pEm->at14C.word = 0x55606;
                }
            }
            if (pEm->at14C.bytes[1] == 0x63) {
                pEm->Spd_x = 0x224;
                func_800152C8(pEm, 0);
                pEm->pos_y -= 0x708;
                pEm->field_1C2 -= 0x708;
            }
            if (pEm->at14C.bytes[1] == 0x77) {
                pEm->field_1D3 &= 0x7F;
                pEm->Be_flg &= ~4;
                pEm->Be_flg &= ~8;
            }
        }
        pEm->Routine_3 += func_8002959C((unsigned char *)pEm, pEm->field_190, pEm->field_194, 0x400);
        if (pEm->field_10C < *(s16 *)((unsigned char *)pEm + 0x1C2)) {
            if ((pEm->at14C.bytes[1] < 0xF) && (pEm->at14C.bytes[1] & 1)) {
                func_80042A84(pEm);
            }
        }
        break;
    case 4:
        if (pEm->pOn_om != NULL) {
            func_80038834(&D_800CFBB0, pEm->pOn_om, pEm->unk_09 << 8, 0x3E8);
        }
        pEm->unk_05 = 0;
        pEm->unk_06 = 0;
        pEm->Routine_3 = 0;
        D_800CFB90[0] &= ~0x40;
        return;
    default:
        break;
    }
    if ((*pEm->p178 & 0x4000) != 0) {
        func_8005C018(1, (((*pEm->p178 & 0x2000) >> 13) * 3) + 4, pEm);
        D_800CFBAE[0] |= 4;
    }
}
