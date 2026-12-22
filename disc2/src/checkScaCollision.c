/* identical to func_8004C1BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} Vec16;

/* Bio2/def/BYTECODE.H tagAT_DATA (0x20 bytes) */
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

typedef struct {
    /* 0x000 */ s32 Be_flg;
    u8 pad04[0x34];
    /* 0x038 */ s32 Pos_x;
    u8 pad3C[4];
    /* 0x040 */ s32 Pos_z;
    u8 pad44[0x32];
    /* 0x076 */ s16 Cdir_y;
    u8 pad78[0xC];
    /* 0x084 */ SAtd Atd[1];
    u8 padA4[0xC0];
    /* 0x164 */ u16 Base_pos_x;
    /* 0x166 */ u16 pad166;
    /* 0x168 */ u16 Base_pos_z;
} SEm;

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
} SHead;

extern u8 gGpuWork[];
extern void *gRoomWork;
extern u8 gCurrentActor[];
extern s32 gScaShapeHandlers[];
extern s16 gScaHitFlags;
extern SData **gScaHitListPtr;
extern s32 gScaOldX;
extern s32 gScaOldZ;
extern SData *gScaHitData;

s32 scaGetAreaQuadrant(s32 X, s32 Z, s32 Sx, s32 Sz);
s32 sinQ12(s32 a0);
s32 cosQ12(s16 a0);
s32 ratan2(s32 a0, s32 a1);
u32 scaCheckDiagonalRectLine(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckRectDiag(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckDiagLineXZ(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaTestPointInArea(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckOctagon(Vec16 *pPos, s32 R, SData *pT_xz);
u32 scaCheckCircle(Vec16 *pPos, s32 R, SData *pT_xz);

/**
 * Tests a world position/radius against scenario collision (SCA) entries and resolves hits.
 * Filters by floor/type/id, dispatches shape-specific handlers, and returns accumulated hit flags.
 */
u32 checkScaCollision(Vec16 *pPos, s32 R, u32 Floor, u32 Flg) {
    SEm *pEm;
    SData *pT_xz;
    SData *pEnd;
    u32 Area;
    u32 Id_mask;
    u32 cur_flags;
    u32 new_flags;
    s32 rot_r;
    s32 Pos_x;
    s32 Pos_z;

    {
        u8 *pG = gGpuWork;

        gScaHitListPtr = (SData **)(pG + 0x3908);
        *gScaHitListPtr = 0;
        pEm = (SEm *)(*(void **)(pG + 0x2148));
    }
    Id_mask = Flg & 0xFFFF;
    Flg >>= 16;
    pT_xz = *(SData **)((u8 *)gRoomWork + 0x20);
    pEnd = pT_xz + ((SHead *)pT_xz)->Num;
    Pos_x = pPos->vx;
    Pos_z = pPos->vz;
    Area = scaGetAreaQuadrant(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);
    Pos_x += R;
    Pos_z += R;
    gScaHitFlags = 0;

    goto next;
loop2:
    {
        if ((pT_xz->Type & Area) == 0) {
            goto next;
        }

        if ((R & 1) != 0) {
            s16 Ang;
            s32 Tmp_x;
            s32 Tmp_z;

            do {
                do {
                    Tmp_x = (pT_xz->X + (pT_xz->W >> 1)) - Pos_x;
                    Pos_z = (pT_xz->Z + (pT_xz->D >> 1)) - Pos_z;
                    Tmp_z = Pos_z;
                    Ang = ratan2(Tmp_z, Tmp_x);
                } while (0);
            } while (0);
            Ang -= pEm->Cdir_y;
            Ang &= 0xFFF;
            if ((Ang & 0xC00) == 0xC00) {
                Ang = 0x1000 - Ang;
            } else if ((Ang & 0x800) != 0) {
                Ang -= 0x800;
            } else if ((Ang & 0x400) != 0) {
                Ang = 0x800 - Ang;
            }
            Pos_z = pEm->Atd[0].D;
            R = pEm->Atd[0].W;
            do {
                if (pEm->Atd[0].D < pEm->Atd[0].W) {
                    R = Pos_z + (((R - Pos_z) * cosQ12(Ang)) >> 12);
                } else {
                    R += ((Pos_z - R) * sinQ12(Ang)) >> 12;
                }
                rot_r = R;
            } while (0);
            Pos_x = pPos->vx + rot_r;
            Pos_z = pPos->vz + R;
        }

        if ((u32)(Pos_x - pT_xz->X) >= (u32)pT_xz->W + (u32)(R * 2)) {
            goto next;
        }
        if ((u32)(Pos_z - pT_xz->Z) >= (u32)pT_xz->D + (u32)(R * 2)) {
            goto next;
        }
        if ((pT_xz->Id & Id_mask) == 0) {
            goto next;
        }
        if ((pT_xz->Id & Flg) != 0) {
            goto next;
        }
        if ((pT_xz->Floor & Floor) == 0) {
            goto next;
        }

        *gScaHitListPtr = pT_xz;
        gScaHitListPtr++;
        *gScaHitListPtr = 0;

        if (Flg != 0) {
            s32 Dif;

            gScaOldX = pEm->Atd[0].X;
            gScaOldZ = pEm->Atd[0].Z;
            if (((u32 (*)(SEm *, s32, SData *))gScaShapeHandlers[pT_xz->Id & 0xF])(pEm, R, pT_xz) != 0) {
                gScaHitFlags |= 1;

                Dif = pEm->Atd[0].X - gScaOldX;
                Pos_x += Dif;
                pEm->Pos_x += Dif;
                pEm->Base_pos_x += Dif;

                Dif = pEm->Atd[0].Z - gScaOldZ;
                Pos_z += Dif;
                pEm->Pos_z += Dif;
                pEm->Base_pos_z += Dif;
                if (Dif != 0) {
                    pEm->Be_flg |= 0x4000;
                }
            }
        } else {
            switch (pT_xz->Id & 0xF) {
            case 0:
            case 7:
            case 8:
                gScaHitFlags |= 1;
                break;
            case 1:
                new_flags = scaCheckDiagonalRectLine((Vec16 *)pEm->Atd, R, pT_xz);
                cur_flags = (u16)gScaHitFlags;
            ck_update:
                if (R) {
                    cur_flags |= new_flags;
                    gScaHitFlags = cur_flags;
                } else {
                    cur_flags |= new_flags;
                    gScaHitFlags = cur_flags;
                }
                break;
            case 2:
                new_flags = scaCheckRectDiag((Vec16 *)pEm->Atd, R, pT_xz);
                cur_flags = (u16)gScaHitFlags;
                goto ck_update;
            case 3:
                new_flags = scaCheckDiagLineXZ((Vec16 *)pEm->Atd, R, pT_xz);
                cur_flags = (u16)gScaHitFlags;
                goto ck_update;
            case 4:
                new_flags = scaTestPointInArea((Vec16 *)pEm->Atd, R, pT_xz);
                cur_flags = (u16)gScaHitFlags;
                goto ck_update;
            case 5:
                new_flags = scaCheckOctagon((Vec16 *)pEm->Atd, R, pT_xz);
                cur_flags = (u16)gScaHitFlags;
                goto ck_update;
            case 6:
                new_flags = scaCheckCircle((Vec16 *)pEm->Atd, R, pT_xz);
                cur_flags = (u16)gScaHitFlags;
                goto ck_update;
            case 9:
                gScaHitFlags |= 3;
                break;
            case 10:
                gScaHitFlags |= 4;
                break;
            case 11:
                gScaHitFlags |= 8;
                break;
            case 12:
                gScaHitFlags |= 0x10;
                gScaHitData = pT_xz;
                break;
            default:
                break;
            }
        }
    }
next:
    do {
        if (++pT_xz != pEnd) {
            goto loop2;
        }
    } while (0);
    return gScaHitFlags;
}
