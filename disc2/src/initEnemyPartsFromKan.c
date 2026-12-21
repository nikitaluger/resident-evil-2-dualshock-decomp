typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u32 Be_flg; u32 Attribute; u32 *pTmd; u32 *pPacket; u32 *pTmd2; u32 *pPacket2;
    s16 M[3][3]; u8 padM[2]; s32 Pos_x; s32 Pos_y; s32 Pos_z;
    s16 Old_x; s16 Old_y; s16 Old_z; u8 padOld[0x48 - 0x3E];
    MATRIX Workm; s16 Cdir_x; s16 Cdir_y; s16 Cdir_z; u8 padCdir[2];
    u32 Poly_rgb; u32 *pSuper; u8 Parts_no; u8 padParts[0x94 - 0x79];
    u8 *pOya_parts; s16 Free[10];
} PARTS_W;

typedef struct {
    u32 Be_flg; u8 pad04[0x24 - 4]; s16 M[3][3]; u8 padM2[0x80 - 0x36];
    u32 *pSuper; u8 pad84[0x107 - 0x84]; u8 Parts_num; u8 pad108[0x11C - 0x108];
    MATRIX Super_matrix; s16 Super_vector[4]; u8 pad144[0x198 - 0x144]; PARTS_W *pSin_parts_ptr;
} ENEMY_WORK;

typedef struct {
    u16 dummy00; u16 Bone_ofs; u16 Parts_cnt; u16 Rec_hi;
} KAN_HEAD;

extern MATRIX gIdentityMatrix;

/**
 * Initializes an enemy's parts work array from its KAN skeleton: resets each
 * part's rotation/position matrices, copies its position from the skeleton,
 * then links every child part's super matrix to its parent's work matrix.
 */
void initEnemyPartsFromKan(ENEMY_WORK *enemy, u16 *skeleton) {
    volatile s32 Rsv[30];
    u32 linkCount, partIndex, partsRemaining, childCount;
    PARTS_W *partsBase, *part;
    u8 *linkBase, *childEntry;
    u32 *linkPtr;
    s16 *positions;

    partIndex = 0;
    positions = &((s16 *)skeleton)[4];
    partsRemaining = enemy->Parts_num;
    part = enemy->pSin_parts_ptr;
    partsBase = part;
    linkCount = ((KAN_HEAD *)skeleton)->Parts_cnt;
    linkBase = (u8 *)skeleton + (skeleton[0] & 0xFFFC);
    linkPtr = (u32 *)linkBase;

    part->pSuper = (u32 *)enemy->M;
    part->pOya_parts = (u8 *)&enemy->Be_flg;
    *(u32 *)&enemy->Super_vector[0] = 0;
    enemy->Super_vector[2] = 0;
    enemy->Super_matrix = gIdentityMatrix;
    enemy->pSuper = (u32 *)&enemy->Super_matrix;

    while (partsRemaining-- > 0) {
        part->Poly_rgb = 0x808080;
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
        *(u32 *)&part->Cdir_x = 0;
        part->Cdir_z = 0;
        part->Free[0] = 0;
        part->Free[1] = 0;
        part->Free[2] = 0;
        part->Free[3] = 0;
        part->Free[4] = 0;
        part->Free[5] = 0;
        part->Be_flg = 1;
        *(s16 *)&part->Workm.t[0] = 0;
        part->Parts_no = partIndex;
        part->Pos_x = (s32)positions[0];
        part->Old_x = (s16)part->Pos_x;
        part->Pos_y = (s32)positions[1];
        part->Old_y = (s16)part->Pos_y;
        part->Pos_z = (s32)positions[2];
        part->Old_z = (s16)part->Pos_z;
        positions += 3;
        if (linkCount != 0) {
            childEntry = linkBase + (*linkPtr >> 16);
            childCount = *linkPtr & 0xFFFF;
            while (childCount-- > 0) {
                partsBase[*childEntry].pSuper = (u32 *)&part->Workm;
                partsBase[*childEntry].pOya_parts = (u8 *)&part->Be_flg;
                childEntry++;
            }
            linkPtr++;
            linkCount--;
        } else {
            part->pSuper = (u32 *)&gIdentityMatrix;
            part->pOya_parts = NULL;
        }
        part++;
        partIndex++;
    }
}
