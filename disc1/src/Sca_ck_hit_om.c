typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u16 W;
    u16 D;
    u8 pad10[4];
    s16 Ofs_y;
    u8 pad16[4];
    u16 At_h;
    s16 Atw_x;
    s16 Atw_z;
} AT_DATA;

typedef struct {
    u32 Be_flg;
    u8 pad4[0x34];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad44[2];
    s16 Old_y;
    u8 pad48[0x3C];
    AT_DATA Atd[1];
    u8 padA4[0x62];
    u8 nFloor;
} OBJ_MODEL_WORK;

typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u16 Id;
    u16 Type;
    u32 Floor;
} SCA_DATA;

typedef struct {
    s16 Cx;
    s16 Cz;
    u32 Num;
} SCA_HEAD;

extern void *gCurrentRoom;
extern s16 Sca_hit_om;
s32 scaGetAreaQuadrant(s32, s32, s32, s32);
s32 scaResolveRectAxisCollision(void *, s32, SCA_DATA *);

/**
 * Checks an object model's XZ footprint against the room's SCA collision areas, accumulating hit flags
 * in Sca_hit_om. An area counts when its Type quadrant mask, X/Z extents, Id attribute/exclusion bits
 * and Floor bit all match: solid areas set bit 0 (resolving a push-out when an exclusion mask is
 * given) and Id kind 10 sets bit 2 (drop). Returns the flags; Om_move uses them to start falling boxes
 * and to block pushed objects.
 */
u32 Sca_ck_hit_om(OBJ_MODEL_WORK *pOm, u32 Att, u32 Exclude) {
    SCA_DATA *pSca;
    SCA_DATA *pScaEnd;
    u16 Quadrant;
    u32 Id;
    u32 FloorBit;
    s32 Pos_x;
    s32 Pos_z;
    s32 Rx;
    s32 Rz;

    (void) Att;
    if ((pOm->Be_flg & 8) != 0) {
        return 0;
    }

    Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x;
    Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z;
    pSca = *(SCA_DATA **) ((u8 *) gCurrentRoom + 0x20);
    pScaEnd = pSca + ((SCA_HEAD *) pSca)->Num;
    Quadrant = scaGetAreaQuadrant(Pos_x, Pos_z, ((SCA_HEAD *) pSca)->Cx, ((SCA_HEAD *) pSca)->Cz);
    Rx = pOm->Atd[0].W;
    Rz = pOm->Atd[0].D;
    FloorBit = 1UL << pOm->nFloor;
    Sca_hit_om = 0;
    Pos_x += Rx;
    Pos_z += Rz;
    Rx <<= 1;
    Rz <<= 1;

    goto next;
loop2:
    if ((pSca->Type & Quadrant) == 0) {
        goto next;
    }
    if ((u32) (Pos_x - pSca->X) >= (u32) pSca->W + (u32) Rx) {
        goto next;
    }
    if ((u32) (Pos_z - pSca->Z) >= (u32) pSca->D + (u32) Rz) {
        goto next;
    }
    Id = pSca->Id;
    if ((Id & 0x4000) == 0) {
        goto next;
    }
    if ((Id & Exclude) != 0) {
        goto next;
    }
    if ((pSca->Floor & FloorBit) == 0) {
        goto next;
    }

    if ((pSca->Id & 0xF) != 10) {
        if (Exclude != 0) {
            scaResolveRectAxisCollision(pOm, Rz >> 1, pSca);
            Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x + (Rx >> 1);
            Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z + (Rz >> 1);
        }
        Sca_hit_om |= 1;
    } else {
        Sca_hit_om |= 4;
    }
next:
    do {
        if (++pSca != pScaEnd) {
            goto loop2;
        }
    } while (0);
    return (u32) Sca_hit_om;
}
