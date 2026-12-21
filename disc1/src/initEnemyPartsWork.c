s32 isEventFlagSet(s32 arg0, u32 arg1);
s32 RotMatrix();
extern u8 gGameStatusFlags[];
extern u16 gEnemy1Life;

/* One 0xAC-byte part of an enemy's parts array (PARTS_W); only the fields used here. */
typedef struct {
    /* 0x00 */ s32 flags;        /* Be_flg: 0x40 keep work matrix, 0x01 present */
    /* 0x04 */ s32 attribute;
    /* 0x08 */ void *pTmd;
    /* 0x0C */ void *pPacket;
    /* 0x10 */ void *pTmd2;
    /* 0x14 */ void *pPacket2;
    /* 0x18 */ s32 m[5];         /* rotation matrix m[3][3] plus pad */
    /* 0x2C */ s32 posX;         /* matrix translation */
    /* 0x30 */ s32 posY;
    /* 0x34 */ s32 posZ;
    /* 0x38 */ s16 oldX;
    /* 0x3A */ s16 oldY;
    /* 0x3C */ s16 oldZ;
    /* 0x3E */ u8 pad3E[0xA];
    /* 0x48 */ s32 workm[8];     /* MATRIX work area (rotation + translation) */
    /* 0x68 */ s16 cdirX;        /* direction angles fed to RotMatrix */
    /* 0x6A */ s16 cdirY;
    /* 0x6C */ s16 cdirZ;
    /* 0x6E */ u16 pad6E;
    /* 0x70 */ u32 polyRgb;
    /* 0x74 */ void *pSuper;     /* parent part's work matrix */
    /* 0x78 */ s16 partsNo;
    /* 0x7A */ u16 pad7A;
    /* 0x7C */ s16 rotX;
    /* 0x7E */ s16 rotY;
    /* 0x80 */ s16 rotZ;
    /* 0x82 */ u8 pad82[6];
    /* 0x88 */ void *pSaDatHead;
    /* 0x8C */ u8 pad8C[8];
    /* 0x94 */ void *pOyaParts;  /* parent part */
    /* 0x98 */ s16 free0;
    /* 0x9A */ s16 free1;
    /* 0x9C */ u8 pad9C[0x10];
} EnemyPartsView;

/* ENEMY_WORK fields touched by this init routine. */
typedef struct {
    /* 0x000 */ u8 pad00[4];
    /* 0x004 */ s8 routine0;
    /* 0x005 */ s8 routine1;
    /* 0x006 */ u8 pad06[0x14B];
    /* 0x151 */ s8 unk151;
    /* 0x152 */ u8 pad152[4];
    /* 0x156 */ u16 life;
    /* 0x158 */ u8 pad158[0xA];
    /* 0x162 */ s16 maxLife;
    /* 0x164 */ u8 pad164[0x34];
    /* 0x198 */ EnemyPartsView *pParts;
    /* 0x19C */ u8 pad19C[0x1C];
    /* 0x1B8 */ void *pEnemyNeck;
    /* 0x1BC */ u8 pad1BC[4];
    /* 0x1C0 */ s8 neckFlg;
    /* 0x1C1 */ u8 pad1C1[0x5B];
    /* 0x21C */ s16 flags21C;
    /* 0x21E */ u8 pad21E[2];
    /* 0x220 */ s16 turnAngle;
    /* 0x222 */ u8 pad222[1];
    /* 0x223 */ s8 unk223;
    /* 0x224 */ s16 turnTimer;
    /* 0x226 */ u8 pad226[4];
    /* 0x22A */ s8 unk22A;
} EnemyWorkView;

/**
 * Sets up part 15 of an enemy's parts array: part 0 becomes its parent (both the
 * parent pointer and the parent's work matrix), its transform is (8, -0x1AD, 0)
 * with the rotation rebuilt from a zeroed direction vector, and it is flagged
 * present/keep-work-matrix. Also clears the per-frame enemy fields, and when the
 * 0x10000000 system flag is set resets the enemy to routine 1 with 0xC8 max life.
 */
void initEnemyPartsWork(EnemyWorkView *pEm) {
    EnemyPartsView *pParts;

    if (*(s32 *)gGameStatusFlags & 0x10000000) {
        pEm->pEnemyNeck = (void *)(gGameStatusFlags + 0x20);
        pEm->neckFlg = 0;
        pEm->routine0 = 1;
        pEm->routine1 = 0;
        pEm->maxLife = 0xC8;
        pEm->life = gEnemy1Life;
    }
    pParts = pEm->pParts;
    pEm->flags21C = 0;
    pEm->turnTimer = 0;
    pEm->turnAngle = 0;
    pEm->unk223 = 0;
    pEm->unk22A = 0;
    pEm->unk151 = 0;
    pParts[15].pSuper = &pParts[0].workm;
    pParts[15].posX = 8;
    pParts[15].flags = 0;
    pParts[15].pOyaParts = &pParts[0];
    pParts[15].posY = -0x1AD;
    pParts[15].posZ = 0;
    pParts[15].cdirX = 0;
    pParts[15].cdirY = 0;
    pParts[15].cdirZ = 0;
    RotMatrix(&pParts[15].cdirX, &pParts[15].m[0]);
    pParts[15].free0 = 0;
    pParts[15].free1 = 0;
    pParts[15].flags |= 0x40;
    if (isEventFlagSet((s32)(gGameStatusFlags + 0x4C7C), 0xFF) != 0) {
        pParts[15].flags |= 1;
    }
}
