/* identical to func_80037EAC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned int Be_flg;
    unsigned char pad[0x106 - 4];
    unsigned char nFloor;
    unsigned char pad107[0x1F8 - 0x107];
} OM_WORK;

typedef struct {
    unsigned char pad[0x106];
    unsigned char nFloor;
    unsigned char pad107[0x1E4 - 0x107];
    void *pOn_om;
} ENEMY_WORK;

extern OM_WORK D_800D02DC[];
extern OM_WORK *D_800D41DC;

int func_80037D64(ENEMY_WORK *, OM_WORK *);

OM_WORK *func_80037EC8(ENEMY_WORK *pEm) {
    OM_WORK *pOm;

    for (pOm = D_800D02DC; pOm < D_800D41DC; pOm++) {
        if (((pOm->Be_flg & 0x101) == 0x101) && (pEm->nFloor == pOm->nFloor) && (pEm->pOn_om != pOm) && (func_80037D64(pEm, pOm) != 0)) {
            return pOm;
        }
    }
    return 0;
}
