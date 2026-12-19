/* identical to func_8001A9BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    short vx;
    short vy;
    short vz;
    short pad;
} SVECTOR;

typedef struct {
    unsigned char pad[0x68];
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned char pad6E[0x94 - 0x6E];
    void *pOya_parts;
} PARTS_W;

typedef struct {
    unsigned char pad[0x74];
    short Cdir_x;
    short Cdir_y;
    short Cdir_z;
    unsigned char pad7A[0x198 - 0x7A];
    void *pSin_parts_ptr;
} ENEMY_WORK;

void func_8001A9BC(ENEMY_WORK *pEm, PARTS_W *pParts, SVECTOR *pVec) {
    pVec->vx = pEm->Cdir_x;
    pVec->vy = pEm->Cdir_y;
    pVec->vz = pEm->Cdir_z;
    for (;;) {
        pVec->vx += pParts->Cdir_x;
        pVec->vy += pParts->Cdir_y;
        pVec->vz += pParts->Cdir_z;
        if (pParts == pEm->pSin_parts_ptr) {
            break;
        }
        pParts = (PARTS_W *) pParts->pOya_parts;
    }
}
