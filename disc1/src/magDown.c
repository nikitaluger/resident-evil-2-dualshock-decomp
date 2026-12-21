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

extern u8 gPlMagTypeTbl[];
extern PL_MAG_TBL gPlMagTbl[];

u32 Rnd(void);
void stageSoundEffect(u32 a, void *b);
void copyMatrixToRotMat(void *a, void *b);
void RotMatrix(void *a, void *b);

/**
 * Animates a falling weapon magazine part: while the part's Be_flg bit 0 is set it accelerates the
 * part downward, bounces it off its floor limit (halving the velocity, optionally flipping the
 * horizontal offset and playing a drop sound) and re-orients the part's matrix each step. The part is
 * picked from the enemy's sin parts through the weapon-to-magazine type tables. Called from
 * Player_move.
 */
void magDown(ENEMY_WORK *pEm) {
    PARTS_W *pParts;
    u32 Type;

    Type = pEm->Type & 0x0FFF;
    if (!Type) {
        return;
    }
    Type = gPlMagTypeTbl[Type];
    if (Type) {
        Type--;
        pParts = pEm->pSin_parts_ptr + gPlMagTbl[Type].Parts_no;

        if ((pEm->Id & 1) && pEm->Id < 0xA) {
            pParts += 4;
        }
        if (pEm->Id == 0xE || pEm->Id == 0x41) {
            pParts++;
        }

        if (pParts->Be_flg & 1) {
            pParts->Timer0 += 0x14;
            pParts->Workm.t[1] += pParts->Timer0;
            if (pParts->Old_x < pParts->Workm.t[1]) {
                if (pParts->Timer1 != 0) {
                    pParts->Workm.t[1] = pParts->Old_x;
                    pParts->Timer1--;
                    pParts->Timer0 /= -2;
                    if ((pParts->Timer3 & 2) && (Rnd() & 1)) {
                        pParts->Old_y *= -1;
                        pParts->Old_z *= -1;
                    }
                    stageSoundEffect(0x010E0001, &pParts->Workm.t[0]);
                } else {
                    pParts->Be_flg &= ~1;
                }
            }

            if (pParts->Timer1 != 0 && (pParts->Timer3 & 1)) {
                pParts->Cdir_x = 256;
                RotMatrix(&pParts->Cdir_x, &pParts->M);
                copyMatrixToRotMat(&pParts->M, &pParts->Workm);
                pParts->Workm.t[0] += pParts->Old_y;
                pParts->Workm.t[2] += pParts->Old_z;
            }
            if (pParts->Timer1 == 0) {
                pParts->Cdir_x = 256;
                RotMatrix(&pParts->Cdir_x, &pParts->M);
                copyMatrixToRotMat(&pParts->M, &pParts->Workm);
                pParts->Workm.t[0] += pParts->Old_y;
                pParts->Workm.t[2] += pParts->Old_z;
            }
        }
    }
}
