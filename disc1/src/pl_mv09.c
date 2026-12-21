typedef union {
    s32 w;
    u8 b[4];
} U14C;

/* ENEMY_WORK subset for the player: state machine, position, motion data. */
typedef struct Work2 {
    /*0x00*/ s32 flags;
    /*0x04*/ u8 unk04;
    /*0x05*/ s8  unk05;
    /*0x06*/ u8  unk06;
    /*0x07*/ u8  state;
    /*0x08*/ u8  Id;
    /*0x09*/ u8  Sc_id;
    /*0x0A*/ u8  pad0A[0x2E];
    /*0x38*/ s32 Pos_x;
    /*0x3C*/ s32 Pos_y;
    /*0x40*/ s32 Pos_z;
    /*0x44*/ u8  pad44[0x56];
    /*0x9A*/ u16 unk9A;
    /*0x9C*/ u8  pad9C[0x6A];
    /*0x106*/ u8 nFloor;
    /*0x107*/ u8 pad107[5];
    /*0x10C*/ s16 unk10C;
    /*0x10E*/ u8  pad10E[0xA];
    /*0x118*/ s16 unk118;
    /*0x11A*/ s16 unk11A;
    /*0x11C*/ u8  pad11C[0x28];
    /*0x144*/ s16 unk144;
    /*0x146*/ u8  pad146[2];
    /*0x148*/ s16 unk148;
    /*0x14A*/ u8  pad14A[2];
    /*0x14C*/ U14C motion;
    /*0x150*/ u8  pad150[8];
    /*0x158*/ u16 unk158;
    /*0x15A*/ u8  pad15A[0x11];
    /*0x16B*/ s8  unk16B;
    /*0x16C*/ u8  pad16C[0x24];
    /*0x190*/ s32 unk190;
    /*0x194*/ s32 unk194;
    /*0x198*/ u8  pad198[0x2A];
    /*0x1C2*/ s16 floorY;
    /*0x1C4*/ u8  pad1C4[0xF];
    /*0x1D3*/ u8  unk1D3;
    /*0x1D4*/ u8  pad1D4[0x10];
    /*0x1E4*/ void *pOn_om;
} Work2;

/* Room object (OBJ_MODEL_WORK subset). */
typedef struct Om {
    /*0x00*/ s32 flags;
    /*0x04*/ u8  pad04[0x84];
    /*0x88*/ s32 unk88;
    /*0x8C*/ u8  pad8C[0x12];
    /*0x9E*/ u16 unk9E;
    /*0xA0*/ u8  padA0[0x1F8 - 0xA0];
} Om;

/* Overlay of Om's bounding-box fields at 0x88. */
typedef struct OmSub {
    /*0x00*/ s32 unk00;
    /*0x04*/ u8  pad04[0x12];
    /*0x16*/ u16 unk16;
    /*0x18*/ u8 pad18[0x1F8 - 0x18];
} OmSub;

extern u8 gGameStatusFlags[];
extern u8  gPlayerWork;
extern u8  gRoomObjects[];
extern void * gRoomObjectsEnd[3];

void moveByFacingXZ(void *arg0, s32 arg1);
u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void Oma_set_at(Om *pOm);
s32 Omd_in_check(s32 *arg0, Om *arg1, u32 arg2, s32 arg3);
s32 scaCheckFloor(s32 *arg0, u32 arg1, s32 arg2, s32 arg3);
void Oma_push_out(void *arg0, void *arg1, u32 arg2, u32 arg3);
void padVibSet0(s32 arg0, s32 arg1);
void padVibSet1(s32 arg0, s32 arg1, s32 arg2);
void Pl_water(Work2 *arg0);
void playFootstepSE();

/**
 * pl_mv09: one step of the player's motion state machine (states 0-6).
 * State 0/1 waits for the current motion sequence, 2/3 launches the player
 * and resolves landing against the room objects, 4/5 plays the landing
 * motion and footsteps, and 6 clears the step flag and state.
 */
void pl_mv09(Work2 *p) {
    OmSub *pSub;
    Om *pOm;

    switch (p->state) {
    case 0:
        p->state = 1;
        p->motion.w = 0x70007;
        p->flags |= 4;
    case 1:
        p->state += updateMotionSequence((u8 *)p, p->unk190, p->unk194, 0x200);
        if (p->Id != 0xF) {
            if (p->motion.b[1] != 0x0E) return;
        } else {
            if (p->motion.b[1] != 0x1A) return;
        }
        p->state = 2;
        return;
    case 2:
        p->state = 3;
        p->motion.w = 8;
        p->unk144 = 1000;
        *(volatile u16 *)&p->unk158 = 0;
        p->unk158 = 5;
        p->unk1D3 |= 0x80;
        p->Pos_y += 0x226;
        if (p->Id == 0xF) {
            p->unk144 = 0x258;
            p->unk158 = 3;
            p->Pos_y -= 0x190;
        }
        p->unk148 = 0;
        moveByFacingXZ(p, 0);
        p->nFloor--;
        p->unk16B = 0;
        p->unk118 = p->Pos_x;
        p->unk11A = p->Pos_z;
    case 3:
        {
            s16 t = p->unk158;
            p->unk158 = t + 1;
            p->Pos_y += t * 30;
        }
        p->floorY = scaCheckFloor(&p->Pos_x, p->unk9A, 0x8000, 0);
        p->nFloor = p->Pos_y / -1800;
        for (pOm = (Om *)gRoomObjects;
             pOm < (Om *)gRoomObjectsEnd[0]; pOm++) {
            pSub = (OmSub *)((u8 *)pOm + 0x88);
            if (pOm->flags & 1) {
                if (!(pOm->flags & 2)) {
                    Oma_set_at(pOm);
                    if (Omd_in_check(&p->Pos_x, pOm, p->unk9A, 0)) {
                        if (p->floorY == pSub->unk00 - pSub->unk16) {
                            p->pOn_om = pOm;
                            break;
                        }
                    }
                }
            }
        }
        if (p->pOn_om) {
            Oma_push_out(&gPlayerWork, p->pOn_om, p->Sc_id << 8, 0x30);
        }
        updateMotionSequence((u8 *)p, p->unk190, p->unk194, 0x200);
        if (p->unk10C < p->floorY && p->unk16B == 0) {
            p->unk16B = -0x7B;
        }
        if (p->unk16B & 0x7F) {
            p->unk16B--;
            Pl_water(p);
        }
        if (p->floorY - 0x12C < p->Pos_y) {
            p->state = 4;
            padVibSet0(1, 0);
            padVibSet1(6, 0x96, 0);
        }
        break;
    case 4:
        p->state = 5;
        p->motion.b[0] = 9;
        if ((p->unk06 & 0xC) >= 5) p->motion.b[0] = 7;
        p->motion.b[1] = 4;
        p->motion.b[2] = 7;
        p->Pos_y = p->floorY;
        p->unk1D3 &= 0x7F;
        p->flags &= ~4;
        playFootstepSE(1, 4, p);
        Room_player_flg[0] |= 4;
    case 5:
        if (p->motion.b[1] == 6) {
            playFootstepSE(1, 7, p);
        }
        p->nFloor = p->Pos_y / -1800;
        if (p->pOn_om) {
            Oma_push_out(&gPlayerWork, p->pOn_om, p->Sc_id << 8, 0x30);
        }
        p->state += updateMotionSequence((u8 *)p, p->unk190, p->unk194, 0x200);
        break;
    case 6:
        {
            s32 *q = gGameStatusFlags;
            *q &= ~0x40;
            if (p->pOn_om) {
                Oma_push_out((void *)(q + 8), p->pOn_om, p->Sc_id << 8, 0x3E8);
            }
        }
        p->unk05 = 0;
        p->unk06 = 0;
        p->state = 0;
        break;
    }
}
