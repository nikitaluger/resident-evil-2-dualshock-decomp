/* identical to func_8003D96C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
    u32 Be_flg;
    u8 pad0[0x38 - 4];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad1[0x10E - 0x44];
    u16 Type;
    u8 pad2[0x156 - 0x110];
    s16 Life;
    u8 pad3[0x198 - 0x158];
    PARTS_W *pSin_parts_ptr;
    u8 pad4[0x1B4 - 0x19C];
    u32 *pEnemy_ptr;
    u8 pad5[0x1C1 - 0x1B8];
    u8 Neck_no;
} ENEMY_WORK;

typedef struct {
    u8 pad0[0x214C];
    ENEMY_WORK *ppEnemy_end;
    u8 pad1[0x3A0B - 0x2150];
    u8 Enemy_num;
    u8 pad2[0x3C2C - 0x3A0C];
    ENEMY_WORK *pEnemy[64];
} GLOBAL;

extern GLOBAL gGpuWork;

s32 isqrt(s32);
s32 scaCheckLine(void *a, void *b, s32 c, s32 d);
s32 getTurnDirection(void *a, s32 b, s32 c, s16 d);
s32 isFacingDirection(void *a, void *b);

/**
 * Scans the active enemy list for the nearest enemy in front of pEm that is alive, has line of sight
 * to it and passes the direction check. Stores the chosen enemy in pEm->pEnemy_ptr and returns 1, or
 * points it at itself and returns 0 when none qualifies.
 */
s32 findNearestEnemy(ENEMY_WORK *self, u32 range, s16 dir) {
    GLOBAL *gameWork;
    s32 cdirResult;
    s32 dx;
    s32 dz;
    u32 dist;
    s32 lineResult;
    s32 turnResult;
    ENEMY_WORK *other;
    ENEMY_WORK **ppEnemy;
    ENEMY_WORK *nearest;
    u32 bestDist;

    nearest = 0;
    gameWork = &gGpuWork;
    if (gameWork->Enemy_num == 0) {
        self->pEnemy_ptr = (u32 *)self;
        return 0;
    }
    bestDist = range;
    ppEnemy = gameWork->pEnemy + 2;
    do {
        other = *ppEnemy;
        if (!(other->Be_flg & 1)) {
            ppEnemy++;
            continue;
        }
        if (other->Type & 0xE000) {
            ppEnemy++;
            continue;
        }
        dx = self->Pos_x - other->Pos_x;
        dz = self->Pos_z - other->Pos_z;
        dist = isqrt(dx * dx + dz * dz);
        if ((-1 < other->Life) &&
            ((lineResult = scaCheckLine((void *)self->pSin_parts_ptr[self->Neck_no].Workm.t,
                                       (void *)other->pSin_parts_ptr[other->Neck_no].Workm.t,
                                       0x2080, 1), lineResult == 0) &&
             (turnResult = getTurnDirection(self, other->Pos_x, other->Pos_z, dir), turnResult == 0))) {
            cdirResult = isFacingDirection(self, other);
            if ((cdirResult == 0) && (dist < bestDist)) {
                bestDist = dist;
                nearest = other;
            }
        }
        ppEnemy++;
    } while (ppEnemy != gameWork->ppEnemy_end);
    if (nearest != 0) {
        self->pEnemy_ptr = (u32 *)nearest;
        return 1;
    }
    self->pEnemy_ptr = (u32 *)self;
    return 0;
}
