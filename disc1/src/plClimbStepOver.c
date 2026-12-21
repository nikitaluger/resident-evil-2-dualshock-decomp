typedef union {
    s32 word;
    unsigned char bytes[4];
} MOTION_STATE;

/* Player work subset used by this routine. */
typedef struct {
    s32 Be_flg;
    unsigned char pad04[1];
    unsigned char routine1;
    unsigned char type;
    unsigned char routine3;
    unsigned char id;
    unsigned char scId;
    unsigned char pad0A[0x3C - 0x0A];
    s32 pos_y;
    unsigned char pad40[0x76 - 0x40];
    u16 cdir_y;
    unsigned char pad78[0x106 - 0x78];
    unsigned char nFloor;
    unsigned char pad107[0x10C - 0x107];
    s16 water;
    unsigned char pad10E[0x144 - 0x10E];
    s16 spd_x;
    unsigned char pad146[0x14C - 0x146];
    MOTION_STATE motion;
    unsigned char pad150[0x178 - 0x150];
    u32 *pNowSeq;
    unsigned char pad17C[4];
    s32 motionTbl0;
    s32 motionTbl1;
    unsigned char pad188[0x190 - 0x188];
    s32 motionTbl2;
    s32 motionTbl3;
    unsigned char pad198[0x1C2 - 0x198];
    u16 floorY;
    unsigned char pad1C4[0x1D3 - 0x1C4];
    unsigned char kageFlag;
    unsigned char pad1D4[0x1E4 - 0x1D4];
    void *pOn_om;
} PLAYER_WORK;

void moveByFacingXZ(void *arg0, s32 arg1);
unsigned char Rnd(void);
unsigned int updateMotionSequence(unsigned char *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3);
void Oma_push_out(PLAYER_WORK *pEm, PLAYER_WORK *pOm, unsigned int Id, unsigned int Spd);
void Pl_water(void *arg0);
s32 playFootstepSE(s32 arg0, s32 arg1, void *arg2);

extern PLAYER_WORK gPlayerWork;
extern s32 gGameStatusFlags[];

/**
 * Player ledge-vault movement state machine: aligns facing, advances the climb-over animation, moves
 * the player forward/down past the obstacle, handles water and footstep effects, then restores normal
 * movement state.
 */
void plClimbStepOver(PLAYER_WORK *pEm) {
    u16 cdirY;

    switch (pEm->routine3) {
    case 0:
        pEm->routine3 = 1;
        pEm->motion.bytes[0] = 6;
        if (pEm->type & 2) {
            pEm->motion.bytes[0] = 7;
        }
        pEm->motion.bytes[2] = 7;
        pEm->motion.bytes[1] = 0;
        pEm->motion.word = 0x70000;
        pEm->spd_x = 0x32;
        gGameStatusFlags[0] |= 0x40;
        pEm->Be_flg |= 4;
    case 1:
        updateMotionSequence((unsigned char *)pEm, pEm->motionTbl0, pEm->motionTbl1, 0x200);
        cdirY = pEm->cdir_y;
        if (cdirY & 0x200) {
            pEm->cdir_y = cdirY + ((cdirY >> 2) & 0xFF);
        } else {
            pEm->cdir_y = cdirY - ((cdirY >> 2) & 0xFF);
        }
        if ((pEm->cdir_y & 0x3E0) == 0) {
            pEm->cdir_y &= 0xFF00;
            pEm->routine3 = 2;
            if (pEm->type & 2) {
                pEm->routine1 = 9;
                pEm->routine3 = 0;
            }
        }
        return;
    case 2:
        pEm->routine3 = 3;
        pEm->motion.bytes[0] = 6;
        pEm->motion.bytes[2] = 3;
    case 3:
        if (pEm->pOn_om != NULL) {
            Oma_push_out(&gPlayerWork, pEm->pOn_om, pEm->scId << 8, 4);
        }
        if (pEm->motion.bytes[1] == 0x11) {
            s32 beFlg;
            u16 nf;
            u16 fd;
            nf = pEm->nFloor + 1;
            fd = pEm->kageFlag | 0x80;
            beFlg = pEm->Be_flg | 8;
            pEm->kageFlag = fd;
            pEm->nFloor = nf;
            pEm->Be_flg = beFlg;
        }
        if (pEm->id != 0xF) {
            if (pEm->motion.bytes[1] == 0x1D) {
                pEm->spd_x = 0x3E8;
                moveByFacingXZ(pEm, 0);
                pEm->pos_y -= 0x708;
                pEm->floorY -= 0x708;
            }
            if (pEm->motion.bytes[1] == 0x31) {
                pEm->kageFlag &= 0x7F;
                pEm->Be_flg &= ~4;
                pEm->Be_flg &= ~8;
            }
        } else {
            if (pEm->motion.bytes[1] == 0x39) {
                if (Rnd() & 3) {
                    pEm->motion.word = 0x55606;
                }
            }
            if (pEm->motion.bytes[1] == 0x63) {
                pEm->spd_x = 0x224;
                moveByFacingXZ(pEm, 0);
                pEm->pos_y -= 0x708;
                pEm->floorY -= 0x708;
            }
            if (pEm->motion.bytes[1] == 0x77) {
                pEm->kageFlag &= 0x7F;
                pEm->Be_flg &= ~4;
                pEm->Be_flg &= ~8;
            }
        }
        pEm->routine3 += updateMotionSequence((unsigned char *)pEm, pEm->motionTbl2, pEm->motionTbl3, 0x400);
        if (pEm->water < *(s16 *)((unsigned char *)pEm + 0x1C2)) {
            if ((pEm->motion.bytes[1] < 0xF) && (pEm->motion.bytes[1] & 1)) {
                Pl_water(pEm);
            }
        }
        break;
    case 4:
        if (pEm->pOn_om != NULL) {
            Oma_push_out(&gPlayerWork, pEm->pOn_om, pEm->scId << 8, 0x3E8);
        }
        pEm->routine1 = 0;
        pEm->type = 0;
        pEm->routine3 = 0;
        gGameStatusFlags[0] &= ~0x40;
        return;
    default:
        break;
    }
    if ((*pEm->pNowSeq & 0x4000) != 0) {
        playFootstepSE(1, (((*pEm->pNowSeq & 0x2000) >> 13) * 3) + 4, pEm);
        Room_player_flg[0] |= 4;
    }
}
