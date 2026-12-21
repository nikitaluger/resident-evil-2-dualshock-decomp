/* identical to func_8004C658 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern void *gRoomWork;
extern s16 g_scaHitResult;
s32 scaGetAreaQuadrant(s32, s32, s32, s32);
s32 scaResolveRectAxisCollision(void *, s32, SCA_DATA *);

/**
 * Checks an object model's swept XZ rectangle against the room's SCA collision entries, filtering by
 * area type, floor and id flags. On overlap it resolves the axis collision and accumulates the hit
 * result (bit 0 = blocked, bit 2 = type-10 entry) in g_scaHitResult, which it returns.
 */
u32 scaCheckHitObjectModel(OBJ_MODEL_WORK *pOm, u32 attr, u32 ignoreFlags) {
    SCA_DATA *pSca;
    SCA_DATA *pEnd;
    u16 areaMask;
    u32 Id;
    u32 floorBit;
    s32 Pos_x;
    s32 Pos_z;
    s32 sweepX;
    s32 sweepZ;

    (void) attr;
    if ((pOm->Be_flg & 8) != 0) {
        return 0;
    }

    Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x;
    Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z;
    pSca = *(SCA_DATA **) ((u8 *) gRoomWork + 0x20);
    pEnd = pSca + ((SCA_HEAD *) pSca)->Num;
    areaMask = scaGetAreaQuadrant(Pos_x, Pos_z, ((SCA_HEAD *) pSca)->Cx, ((SCA_HEAD *) pSca)->Cz);
    sweepX = pOm->Atd[0].W;
    sweepZ = pOm->Atd[0].D;
    floorBit = 1UL << pOm->nFloor;
    g_scaHitResult = 0;
    Pos_x += sweepX;
    Pos_z += sweepZ;
    sweepX <<= 1;
    sweepZ <<= 1;

    goto next;
loop2:
    if ((pSca->Type & areaMask) == 0) {
        goto next;
    }
    if ((u32) (Pos_x - pSca->X) >= (u32) pSca->W + (u32) sweepX) {
        goto next;
    }
    if ((u32) (Pos_z - pSca->Z) >= (u32) pSca->D + (u32) sweepZ) {
        goto next;
    }
    Id = pSca->Id;
    if ((Id & 0x4000) == 0) {
        goto next;
    }
    if ((Id & ignoreFlags) != 0) {
        goto next;
    }
    if ((pSca->Floor & floorBit) == 0) {
        goto next;
    }

    if ((pSca->Id & 0xF) != 10) {
        if (ignoreFlags != 0) {
            scaResolveRectAxisCollision(pOm, sweepZ >> 1, pSca);
            Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x + (sweepX >> 1);
            Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z + (sweepZ >> 1);
        }
        g_scaHitResult |= 1;
    } else {
        g_scaHitResult |= 4;
    }
next:
    do {
        if (++pSca != pEnd) {
            goto loop2;
        }
    } while (0);
    return (u32) g_scaHitResult;
}
