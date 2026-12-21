typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x48];
    MATRIX Workm;
    u8 pad68[0x44];
} PARTS_W;

typedef struct {
    u8 pad00[0x198];
    PARTS_W *pSin_parts_ptr;
} SEm;

extern u8 gIdentityMatrix[];
extern u8 *pEnemy;
extern u8 *gEnemy1Ptr;
extern u8 *pEnemy2[];
extern u8 D_800D0378[];

/**
 * Resolves the work matrix an SCE effect command refers to. A kind without bit 7 selects a fixed
 * matrix (identity, an enemy work matrix, or an entry of the D_800D0378 table); a kind with bit 7 set
 * selects a part matrix of the enemy work area named by bits 5-6 and indexed by the low 5 bits.
 */
MATRIX *sceGetWorkMatrix(s8 Work_kind, s8 Work_no) {
    register PARTS_W *pParts;
    register SEm *pEm;

    if (!(Work_kind & 0x80)) {
        switch (Work_kind) {
        case 0:
            return (MATRIX *)gIdentityMatrix;
        case 1:
            return (MATRIX *)(pEnemy + 0x24);
        case 2:
            return (MATRIX *)(gEnemy1Ptr + 0x24);
        case 3:
            return (MATRIX *)(pEnemy2[Work_no] + 0x24);
        case 4:
            return (MATRIX *)(D_800D0378 + Work_no * 0x1F8);
        }
    } else {
        switch ((Work_kind & 0x60) >> 5) {
        case 0:
            pEm = (SEm *)pEnemy;
            break;
        case 1:
            pEm = (SEm *)gEnemy1Ptr;
            break;
        case 2:
            pEm = (SEm *)pEnemy2[Work_no];
            break;
        }
        pParts = &pEm->pSin_parts_ptr[Work_kind & 0x1F];
        return &pParts->Workm;
    }
}
