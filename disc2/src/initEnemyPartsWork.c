/* identical to initEnemyPartsWork in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

/* Initializes one enemy part's work record: links it to the enemy work, resets its two matrices to identity, sets default attribute/color/direction/behavior flags, clears its Free array, and copies its position from the enemy's position table into the part's position and old-position fields. */ void initEnemyPartsWork(ENEMY_WORK *pEm) {
    volatile s32 Rsv[30];
    u16 *partPos;
    PARTS_W *part;
    u32 partCount;

    (void)Rsv;

    partCount = pEm->Parts_num;
    partPos = &((u16 *)pEm->pKan_t_ptr)[4];
    part = pEm->pSin_parts_ptr;

    part->pSuper = (u32 *)&pEm->M;
    part->pOya_parts = (u8 *)&pEm->Be_flg;
    *(u32 *)&pEm->Super_vector.vx = 0;
    pEm->Super_vector.vz = 0;
    pEm->Super_matrix = gIdentityMatrix;
    pEm->pSuper = (u32 *)&pEm->Super_matrix;

    while (partCount-- > 0) {
        *(u32 *)&part->Workm.m[0][0] = 0x1000;
        *(u32 *)&part->Workm.m[0][2] = 0;
        *(u32 *)&part->Workm.m[1][1] = 0x1000;
        *(u32 *)&part->Workm.m[2][0] = 0;
        *(u32 *)&part->Workm.m[2][2] = 0x1000;
        part->Workm.t[0] = 0;
        part->Workm.t[1] = 0;
        part->Workm.t[2] = 0;
        *(u32 *)&part->M[0][0] = 0x1000;
        *(u32 *)&part->M[0][2] = 0;
        *(u32 *)&part->M[1][1] = 0x1000;
        *(u32 *)&part->M[2][0] = 0;
        *(u32 *)&part->M[2][2] = 0x1000;
        part->Attribute = 0;
        part->Poly_rgb = 0x808080;
        *(u32 *)&part->Cdir_x = 0;
        part->Cdir_z = 0;
        part->Be_flg = 1;
        *(s16 *)&part->Workm.t[0] = 0;
        part->Free[0] = 0;
        part->Free[1] = 0;
        part->Free[2] = 0;
        part->Free[3] = 0;
        part->Free[4] = 0;
        part->Free[5] = 0;

        part->Pos_x = (s32)(s16)partPos[0];
        part->Old_x = (s16)part->Pos_x;
        part->Pos_y = (s32)(s16)partPos[1];
        part->Old_y = (s16)part->Pos_y;
        part->Pos_z = (s32)(s16)partPos[2];
        part->Old_z = (s16)part->Pos_z;
        partPos += 3;
        part++;
    }
}
