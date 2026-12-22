typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} Vec16;

/* Bio2/def/BYTECODE.H tagAT_DATA */
typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u16 W;
    u16 D;
    s16 Ofs_x;
    s16 Ofs_z;
    s16 Ofs_y;
    u16 At_w;
    u16 At_d;
    u16 At_h;
    s16 Atw_x;
    s16 Atw_z;
} SAtd;

/* Bio2/prog/OMA.H tagOBJ_MODEL_WORK, offsets verified: Pos_x 0x38, Atd[0] 0x84 */
typedef struct {
    u32 Be_flg;
    u8 pad04[0x34];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad44[0x40];
    SAtd Atd[1];
    u8 padA4[0x154];
} SOm;

/* Bio2/prog/SCA.H tagSCA_DATA (0x10 bytes) */
typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u16 Id;
    u16 Type;
    s32 Floor;
} SData;

typedef struct {
    s16 Cx;
    s16 Cz;
    s32 Num;
    s32 Ceiling;
} SHead;

extern u8 gGame[];
extern void *gCurrentRoom;
extern u8 gRoomObjects[];
extern u8 *gRoomObjectsEnd;
extern s16 gScaFloorY;
extern s32 gScaCeiling;
extern s32 gScaGroundPos;
extern s32 gScaCollisionFlags;
extern s32 gScaCeilingAbove;

s32 scaGetAreaQuadrant(s32 X, s32 Z, s32 Sx, s32 Sz);
void Oma_set_at(SOm *pOm);
s32 Omd_in_check(Vec16 *pPos, SOm *pOm, s32 R, s32 flg);
u32 scaCheckDiagonalRectHit(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckDiagonalPoint(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckDiagonal(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckDiagonalFalling(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckOctagon(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckCircle(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckCapsuleX(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckCapsuleZHit(Vec16 *pPos, s32 R, SData *pT_xz);
s32 scaGetFloorHeight(s32 vx, s32 vz, s32 R, SData *pT_xz);
s32 scaGetRampHeight(Vec16 *pPos, s32 Low_y, s32 High_y, SData *pT_xz);
s32 scaGetRoundHeight(Vec16 *pPos, s32 Low_y, s32 High_y, SData *pT_xz);

#define FLOOR_LEVEL 0x708

/**
 * Collision query for a position of radius R: it first tests the room objects against the point (when
 * flags is 0) to update the hit flags and the tracked floor/ceiling limits, then walks the SCA area
 * entries overlapping the point, dispatching on each entry's Id to its per-type geometry handler.
 * Updates the shared surface limits and returns the tracked surface Y.
 */
s32 scaCheckFloor(Vec16 *pPos, s32 R, u32 Att, u32 Flg) {
    SData *pT_xz;
    SData *pEnd;
    SOm *pOm;
    u32 Area;
    s32 Pos_x;
    s32 Pos_z;
    s32 Low_y;
    s32 High_y;
    s32 Tmp_floor;

    Pos_x = pPos->vx;
    Pos_z = pPos->vz;
    pT_xz = *(SData **)((u8 *)gCurrentRoom + 0x20);
    pEnd = pT_xz + ((SHead *)pT_xz)->Num;
    Area = scaGetAreaQuadrant(Pos_x, Pos_z, ((SHead *)pT_xz)->Cx, ((SHead *)pT_xz)->Cz);
    Pos_x += R;
    Pos_z += R;
    gScaCeiling = ((SHead *)pT_xz)->Ceiling;
    gScaCeilingAbove = gScaCeiling;
    gScaCollisionFlags = 0;
    gScaFloorY = 0;
    gScaGroundPos = 0;
    if (pPos->vy > 0) {
        gScaCollisionFlags = 1;
    }

    if (Flg == 0) {
        for (pOm = (SOm *)gRoomObjects; pOm != (SOm *)gRoomObjectsEnd; pOm++) {
            if ((pOm->Be_flg & 1) == 0) {
                continue;
            }
            if (pPos == (Vec16 *)&pOm->Pos_x) {
                continue;
            }
            Oma_set_at(pOm);
            if (Omd_in_check(pPos, pOm, R, 0) == 0) {
                continue;
            }

            if (pOm->Atd[0].Y - pOm->Atd[0].At_h >= pPos->vy) {
                Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
            } else {
                if (pOm->Atd[0].Y + pOm->Atd[0].At_h < pPos->vy) {
                    continue;
                }
                gScaCollisionFlags |= 1;
                Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
                if (Tmp_floor < gScaGroundPos) {
                    gScaGroundPos = Tmp_floor;
                }
                Tmp_floor = pPos->vy - 1;
            }
            if (Tmp_floor < gScaFloorY) {
                gScaFloorY = (s16)Tmp_floor;
            }
        }
    }

    goto next;
loop2:
    {
        if ((pT_xz->Type & Area) == 0) {
            goto next;
        }
        if ((u32)(Pos_x - pT_xz->X) >= (u32)pT_xz->W + (u32)(R * 2)) {
            goto next;
        }
        if ((u32)(Pos_z - pT_xz->Z) >= (u32)pT_xz->D + (u32)(R * 2)) {
            goto next;
        }
        if ((pT_xz->Id & Att) == 0) {
            goto next;
        }
        if ((pT_xz->Id & 0xF) == 10) {
            goto next;
        }

        Low_y = 0;
        for (Tmp_floor = pT_xz->Floor; (Tmp_floor & 1) == 0; Tmp_floor >>= 1) {
            Low_y -= FLOOR_LEVEL;
        }
        High_y = ((pT_xz->Type >> 6) & 0x1F) * -FLOOR_LEVEL;

        switch (pT_xz->Id & 0xF) {
        case 1:
            if (scaCheckDiagonalRectHit(pPos, R, pT_xz) != 0) {
                goto normal;
            }
            goto next;
        case 2:
            if (scaCheckDiagonalPoint(pPos, R, pT_xz) != 0) {
                goto normal;
            }
            goto next;
        case 3:
            if (scaCheckDiagonal(pPos, R, pT_xz) != 0) {
                goto normal;
            }
            goto next;
        case 4:
            if (scaCheckDiagonalFalling(pPos, R, pT_xz) != 0) {
                goto normal;
            }
            goto next;
        case 5:
            if (scaCheckOctagon(pPos, R, pT_xz) != 0) {
                goto normal;
            }
            goto next;
        case 6:
            if (scaCheckCircle(pPos, R, pT_xz) != 0) {
                goto normal;
            }
            goto next;
        case 7:
            if (scaCheckCapsuleX(pPos, R, pT_xz) != 0) {
                goto normal;
            }
            goto next;
        case 8:
            if (scaCheckCapsuleZHit(pPos, R, pT_xz) != 0) {
                goto normal;
            }
            goto next;
        case 10:
            goto next;
        case 11:
            High_y += scaGetFloorHeight(pPos->vx, pPos->vz, R, pT_xz);
            goto ground;
        case 12:
            High_y += scaGetRampHeight(pPos, Low_y, High_y, pT_xz);
            goto ground;
        case 13:
            High_y = scaGetRoundHeight(pPos, Low_y, High_y, pT_xz);
            goto ground;
        case 0:
        default:
        normal:
            High_y -= (pT_xz->Type >> 11) * 100;
            break;
        }
    ground:
        if (Low_y >= pPos->vy) {
            if (High_y < pPos->vy) {
                gScaCollisionFlags |= 1;
                if (High_y < gScaGroundPos) {
                    gScaGroundPos = High_y;
                }
            } else {
                if (High_y < gScaFloorY) {
                    gScaFloorY = (s16)High_y;
                }
                if (High_y > pPos->vy) {
                    goto next;
                }
            }
        }

        if (pPos->vy < Low_y) {
            gScaCollisionFlags |= 2;
            if (gScaCeilingAbove < Low_y) {
                gScaCeilingAbove = Low_y;
            }
        } else if (gScaCeiling < Low_y) {
            gScaCeiling = Low_y;
        }
    }
next:
    do {
        if (++pT_xz != pEnd) {
            goto loop2;
        }
    } while (0);
    return gScaFloorY;
}
