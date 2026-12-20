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

extern OM_WORK gRoomObjects[];
extern OM_WORK *gRoomObjectsEnd;

int isTargetInAttackBox(ENEMY_WORK *, OM_WORK *);

OM_WORK *func_80037EAC(ENEMY_WORK *pEm) {
    OM_WORK *pOm;

    for (pOm = gRoomObjects; pOm < gRoomObjectsEnd; pOm++) {
        if (((pOm->Be_flg & 0x101) == 0x101) && (pEm->nFloor == pOm->nFloor) && (pEm->pOn_om != pOm) && (isTargetInAttackBox(pEm, pOm) != 0)) {
            return pOm;
        }
    }
    return 0;
}
