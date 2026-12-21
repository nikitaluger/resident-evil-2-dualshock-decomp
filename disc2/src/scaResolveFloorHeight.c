typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[0xA];
    u16 atW;
    u8 pad18[2];
    u16 atH;
    u8 pad1C[2];
    s16 atwZ;
} AttackData;

typedef struct {
    u8 pad0[0x3C];
    s32 posY;
    u8 pad40[0x44];
    AttackData atk[1];
    u8 padA4[0x62];
    u8 floorNo;
    u8 pad107[0x11];
    s16 scaOldX;
    s16 scaOldZ;
} ActorWork;

s32 scaGetFloorHeight(s32, s32, s32, ScaArea *);
s32 scaResolveRectAxisCollision(ActorWork *, s32, ScaArea *);

/**
 * Resolves an actor's Y position and floor index against one SCA floor
 * rectangle.  It first asks scaGetFloorHeight for the height, then, when the
 * actor is outside the rectangle along the relevant axis, either hands off to
 * scaResolveRectAxisCollision or snaps the actor to the nearest 1800-unit floor
 * level.  Always returns 1.
 */
u32 scaResolveFloorHeight(ActorWork *pActor, s32 radius, ScaArea *pArea) {
    s32 entryY;

    scaGetFloorHeight(pActor->atk[0].x, pActor->atk[0].z, radius, pArea);
    entryY = pActor->posY;
    if (pArea->type & 0x20) {
        if ((pActor->scaOldX < pArea->x - radius) || (pArea->x + pArea->w + radius < pActor->scaOldX)) {
            return scaResolveRectAxisCollision(pActor, radius, pArea);
        }
        if ((pActor->atk[0].z < pArea->z) || (pArea->z + pArea->d < pActor->atk[0].z)) {
            pActor->floorNo = (entryY - 900) / -1800;
            pActor->posY = -(pActor->floorNo * 1800);
            return 1;
        }
    } else {
        if (((pActor->scaOldZ + pActor->atk[0].atwZ) < pArea->z - radius) || (pArea->z + pArea->d + radius < (pActor->scaOldZ + pActor->atk[0].atwZ))) {
            return scaResolveRectAxisCollision(pActor, radius, pArea);
        }
        if ((pActor->atk[0].x < pArea->x) || (pArea->x + pArea->w < pActor->atk[0].x)) {
            pActor->floorNo = (entryY - 900) / -1800;
            pActor->posY = -(pActor->floorNo * 1800);
            return 1;
        }
    }
    pActor->posY = scaGetFloorHeight(pActor->atk[0].x, pActor->atk[0].z, radius, pArea) - ((pArea->type >> 6) & 0x1F) * 1800;
    pActor->floorNo = pActor->posY / -1800;
    return 1;
}
