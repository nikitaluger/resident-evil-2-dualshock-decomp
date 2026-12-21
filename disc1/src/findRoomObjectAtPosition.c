/* Attack box record: centre X/Y/Z, X/Z extents, Y offset and height. */
typedef struct {
    int x;
    int y;
    int z;
    unsigned short width;
    unsigned short depth;
    short ofsX;
    short ofsZ;
    unsigned char pad14[6];
    unsigned short height;
} AtBox;

/* One room object model slot. */
typedef struct {
    unsigned int flags;
    unsigned char pad[0x84 - 4];
    AtBox at[1];
    unsigned char pad2[0x1F8 - 0x84 - 0x1C];
} RoomObject;

/* Whole room object list plus its end pointer. */
typedef struct {
    RoomObject objects[32];
    RoomObject *pEnd;
} RoomObjectList;

/* Minimal enemy view: Y position and the object it currently stands on. */
typedef struct {
    unsigned char pad[0x3C];
    int posY;
    unsigned char pad2[0x1E4 - 0x40];
    void *pOnObject;
} EnemyWork;

extern RoomObjectList gRoomObjects;

/**
 * Searches the room object list for an active object at the enemy's height
 * whose XZ footprint, expanded by half the attack width, contains the attack
 * position. Returns that object, or the object the enemy stands on if none.
 */
RoomObject *findRoomObjectAtPosition(EnemyWork *pEnemy, AtBox *pAttack) {
    RoomObject *pObj;
    int spanX;
    int spanZ;
    int outFlags;

    for (pObj = gRoomObjects.objects; pObj < gRoomObjects.pEnd; pObj++) {
        if ((pObj->flags & 0x101) == 0x101) {
            if (((pObj->flags & 2) == 0) && (pEnemy->posY == pObj->at[0].y - pObj->at[0].height)) {
                spanZ = -((int)(pAttack->width) >> 1);
                spanX = spanZ + pObj->at[0].width;
                spanZ += pObj->at[0].depth;
                outFlags = (unsigned int)((pObj->at[0].x - pAttack->x) + spanX) > (unsigned int)(spanX * 2);
                if ((unsigned int)((pObj->at[0].z - pAttack->z) + spanZ) > (unsigned int)(spanZ * 2)) {
                    outFlags |= 2;
                }
                if (outFlags == 0) {
                    return pObj;
                }
            }
        }
    }
    return (RoomObject *)pEnemy->pOnObject;
}
