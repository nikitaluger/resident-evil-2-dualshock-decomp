/* identical to func_80056A38 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x48];
    MATRIX workm;
    u8 pad68[0x44];
} PARTS_W;

typedef struct {
    u8 pad00[0x198];
    PARTS_W *pSin_parts_ptr;
} SEm;

extern u8 gIdentityMatrix[];
extern u8 *gMotionWork;
extern u8 *g_pEnemy;
extern u8 *gDefaultTimer[];
extern u8 gWorkTable[];

/* Returns a MATRIX pointer selected by work kind: identity, motion work, enemy,
 * default timer, table entry, or an actor-part matrix. */
MATRIX *getWorkMatrix(s8 workKind, s8 workNo) {
    register PARTS_W *pParts;
    register SEm *pEm;

    if (!(workKind & 0x80)) {
        switch (workKind) {
        case 0:
            return (MATRIX *)gIdentityMatrix;
        case 1:
            return (MATRIX *)(gMotionWork + 0x24);
        case 2:
            return (MATRIX *)(g_pEnemy + 0x24);
        case 3:
            return (MATRIX *)(gDefaultTimer[workNo] + 0x24);
        case 4:
            return (MATRIX *)(gWorkTable + workNo * 0x1F8);
        }
    } else {
        switch ((workKind & 0x60) >> 5) {
        case 0:
            pEm = (SEm *)gMotionWork;
            break;
        case 1:
            pEm = (SEm *)g_pEnemy;
            break;
        case 2:
            pEm = (SEm *)gDefaultTimer[workNo];
            break;
        }
        pParts = &pEm->pSin_parts_ptr[workKind & 0x1F];
        return &pParts->workm;
    }
}
