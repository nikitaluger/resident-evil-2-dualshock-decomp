/* identical to func_80042644 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    s32 Pos_x, Pos_y, Pos_z;
    s16 Old_x, Old_y, Old_z, Old_x2, Old_y2, Old_z2;
    u16 dummy00;
    MATRIX Workm;
    s16 Cdir_x, Cdir_y, Cdir_z;
    u16 dummy01;
    u32 Poly_rgb;
    u32 *pSuper;
    u8 Parts_no;
    s8 Timer1;
    s8 Timer2;
    u8 Sabun_flg;
    s16 Rot_x, Rot_y, Rot_z, Sabun_cnt0;
    s16 Timer0, Timer3;
    u32 *pSa_dat_head;
    s16 Size_x, Size_y, Size_z, dummy03;
    u32 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    u8 pad0[8];
    u8 Id;
    u8 pad1[0x10E - 9];
    u16 Type;
    u8 pad2[0x198 - 0x110];
    PARTS_W *pSin_parts_ptr;
} ENEMY_WORK;

typedef struct {
    u8 Parts_no;
    s8 V_y;
    u8 V_xz;
    u8 Flg;
    s16 Dir;
} PL_MAG_TBL;

extern u8 D_800A6E33[];
extern PL_MAG_TBL D_800A6E4C[];

u32 func_80015FE8(void);
void func_8005BA00(u32 a, void *b);
void func_8008D9FC(void *a, void *b);
void func_8008E1AC(void *a, void *b);

void func_8004261C(ENEMY_WORK *pEm) {
    PARTS_W *pP_ptr;
    u32 Type;

    Type = pEm->Type & 0x0FFF;
    if (!Type) {
        return;
    }
    Type = D_800A6E33[Type];
    if (Type) {
        Type--;
        pP_ptr = pEm->pSin_parts_ptr + D_800A6E4C[Type].Parts_no;

        if ((pEm->Id & 1) && pEm->Id < 0xA) {
            pP_ptr += 4;
        }
        if (pEm->Id == 0xE || pEm->Id == 0x41) {
            pP_ptr++;
        }

        if (pP_ptr->Be_flg & 1) {
            pP_ptr->Timer0 += 0x14;
            pP_ptr->Workm.t[1] += pP_ptr->Timer0;
            if (pP_ptr->Old_x < pP_ptr->Workm.t[1]) {
                if (pP_ptr->Timer1 != 0) {
                    pP_ptr->Workm.t[1] = pP_ptr->Old_x;
                    pP_ptr->Timer1--;
                    pP_ptr->Timer0 /= -2;
                    if ((pP_ptr->Timer3 & 2) && (func_80015FE8() & 1)) {
                        pP_ptr->Old_y *= -1;
                        pP_ptr->Old_z *= -1;
                    }
                    func_8005BA00(0x010E0001, &pP_ptr->Workm.t[0]);
                } else {
                    pP_ptr->Be_flg &= ~1;
                }
            }

            if (pP_ptr->Timer1 != 0 && (pP_ptr->Timer3 & 1)) {
                pP_ptr->Cdir_x = 256;
                func_8008E1AC(&pP_ptr->Cdir_x, &pP_ptr->M);
                func_8008D9FC(&pP_ptr->M, &pP_ptr->Workm);
                pP_ptr->Workm.t[0] += pP_ptr->Old_y;
                pP_ptr->Workm.t[2] += pP_ptr->Old_z;
            }
            if (pP_ptr->Timer1 == 0) {
                pP_ptr->Cdir_x = 256;
                func_8008E1AC(&pP_ptr->Cdir_x, &pP_ptr->M);
                func_8008D9FC(&pP_ptr->M, &pP_ptr->Workm);
                pP_ptr->Workm.t[0] += pP_ptr->Old_y;
                pP_ptr->Workm.t[2] += pP_ptr->Old_z;
            }
        }
    }
}
