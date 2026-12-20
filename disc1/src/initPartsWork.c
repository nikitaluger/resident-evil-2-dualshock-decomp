typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 Be_flg;
    s32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    s16 M[3][3];
    u8 padM[2];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    s16 Old_x;
    s16 Old_y;
    s16 Old_z;
    s16 Old_x2;
    s16 Old_y2;
    s16 Old_z2;
    u16 dummy00;
    MATRIX Workm;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u16 dummy01;
    u32 Poly_rgb;
    u32 *pSuper;
    u8 pad78[0x1C];
    u8 *pOya_parts;
    s16 Free[10];
} PARTS_W;

typedef struct {
    s32 Be_flg;
    u8 pad04[0x20];
    MATRIX M;
    u8 pad44[0x3C];
    u32 *pSuper;
    u8 pad84[0x83];
    u8 Parts_num;
    u8 *pKan_t_ptr;
    u8 pad10C[0x10];
    MATRIX Super_matrix;
    SVECTOR Super_vector;
    u8 pad144[0x54];
    PARTS_W *pSin_parts_ptr;
} ENEMY_WORK;

extern MATRIX gIdentityMatrix;

/**
 * Initializes the per-part work array of an enemy model: sets the super matrix/vector to identity,
 * points each PARTS_W at its matrices, resets matrices, colour, angle and flags, and loads each part's
 * position from the KAN table into Pos_* and Old_*.
 */
void initPartsWork(ENEMY_WORK *pEm) {
    volatile s32 Rsv[30];
    u16 *pSrcPos;
    PARTS_W *pPart;
    u32 partCount;

    (void)Rsv;

    partCount = pEm->Parts_num;
    pSrcPos = &((u16 *)pEm->pKan_t_ptr)[4];
    pPart = pEm->pSin_parts_ptr;

    pPart->pSuper = (u32 *)&pEm->M;
    pPart->pOya_parts = (u8 *)&pEm->Be_flg;
    *(u32 *)&pEm->Super_vector.vx = 0;
    pEm->Super_vector.vz = 0;
    pEm->Super_matrix = gIdentityMatrix;
    pEm->pSuper = (u32 *)&pEm->Super_matrix;

    while (partCount-- > 0) {
        *(u32 *)&pPart->Workm.m[0][0] = 0x1000;
        *(u32 *)&pPart->Workm.m[0][2] = 0;
        *(u32 *)&pPart->Workm.m[1][1] = 0x1000;
        *(u32 *)&pPart->Workm.m[2][0] = 0;
        *(u32 *)&pPart->Workm.m[2][2] = 0x1000;
        pPart->Workm.t[0] = 0;
        pPart->Workm.t[1] = 0;
        pPart->Workm.t[2] = 0;
        *(u32 *)&pPart->M[0][0] = 0x1000;
        *(u32 *)&pPart->M[0][2] = 0;
        *(u32 *)&pPart->M[1][1] = 0x1000;
        *(u32 *)&pPart->M[2][0] = 0;
        *(u32 *)&pPart->M[2][2] = 0x1000;
        pPart->Attribute = 0;
        pPart->Poly_rgb = 0x808080;
        *(u32 *)&pPart->Cdir_x = 0;
        pPart->Cdir_z = 0;
        pPart->Be_flg = 1;
        *(s16 *)&pPart->Workm.t[0] = 0;
        pPart->Free[0] = 0;
        pPart->Free[1] = 0;
        pPart->Free[2] = 0;
        pPart->Free[3] = 0;
        pPart->Free[4] = 0;
        pPart->Free[5] = 0;

        pPart->Pos_x = (s32)(s16)pSrcPos[0];
        pPart->Old_x = (s16)pPart->Pos_x;
        pPart->Pos_y = (s32)(s16)pSrcPos[1];
        pPart->Old_y = (s16)pPart->Pos_y;
        pPart->Pos_z = (s32)(s16)pSrcPos[2];
        pPart->Old_z = (s16)pPart->Pos_z;
        pSrcPos += 3;
        pPart++;
    }
}
