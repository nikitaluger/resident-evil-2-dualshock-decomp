/* identical to func_80050858 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} Vec16;

typedef struct {
    s16 X;
    s16 Z;
    u16 W;
    u16 D;
    u16 Id;
    u16 Type;
    s32 Floor;
} SData;

typedef struct {
    s16 Cx;
    s16 Cz;
    s32 Num;
    s32 Ceiling;
} SHead;

extern void *gRoomWork;
extern s32 gScaLineCheckMask;
extern u8 gScaLineCheckSkipTbl[];

#define FLOOR_LEVEL 0x708

/**
 * Tests whether a line segment intersects any active SCA collision rectangle in the room.
 * Optionally also checks the vertical overlap against the entry's floor/ceiling range. Returns 1 on hit, 0 if clear.
 */
u32 scaCheckLine(Vec16 *start, Vec16 *end, u32 attrMask, u32 checkHeight) {
    register SData *entry;
    SData *entryEnd;
    register s32 X;
    register s32 Z;
    register s32 X2;
    register s32 Z2;
    register s32 cross;
    s32 farX;
    s32 farZ;

    entry = *(SData **)((u8 *)gRoomWork + 0x20);
    entryEnd = entry + ((SHead *)entry)->Num;

loop:
    if (++entry == entryEnd) {
        goto loop_end;
    }

    do {
        if (!(entry->Id & attrMask)) {
            goto loop;
        }
    } while (0);

    if (gScaLineCheckSkipTbl[entry->Id & 0xF]) {
        goto loop;
    }

    gScaLineCheckMask = 3;

    if ((u32)(start->vx - entry->X) < entry->W && (u32)(start->vz - entry->Z) < entry->D) {
        gScaLineCheckMask = 2;
        goto zy_ck;
    }
    if ((u32)(end->vx - entry->X) < entry->W &&
        (X2 = end->vz - entry->Z, X2 = (u32)X2 < entry->D)) {
        gScaLineCheckMask ^= 1;
        goto zy_ck;
    }

    X = start->vx - entry->X;
    Z = start->vz - entry->Z;
    X2 = end->vx - entry->X;
    Z2 = end->vz - entry->Z;

    cross = (entry->W * Z - entry->D * X) ^ (entry->W * Z2 - entry->D * X2);

    X = entry->X - start->vx;
    Z = entry->Z - start->vz;
    farX = entry->X + entry->W;
    X2 = farX - start->vx;
    farZ = entry->Z + entry->D;
    Z2 = farZ - start->vz;

    cross &= ((start->vx - end->vx) * Z - (start->vz - end->vz) * X) ^
               ((start->vx - end->vx) * Z2 - (start->vz - end->vz) * X2);

    if (cross < 0) {
        goto zy_ck;
    }

    X = start->vx - entry->X;
    Z = start->vz;
    Z = (u32)Z - (u32)farZ;
    Z = -(u32)Z;
    X2 = end->vx - entry->X;

    cross = (entry->W * Z - entry->D * X) ^ (entry->W * (farZ - end->vz) - entry->D * X2);

    X = entry->X - start->vx;
    Z = start->vz;
    Z = (u32)Z - (u32)farZ;
    Z = -(u32)Z;
    X2 = farX - start->vx;
    Z2 = entry->Z - start->vz;

    cross &= ((start->vx - end->vx) * Z - (start->vz - end->vz) * X) ^
               ((start->vx - end->vx) * Z2 - (start->vz - end->vz) * X2);

    if (cross >= 0) {
        goto loop;
    }

zy_ck:
    if (!checkHeight) {
        goto hit;
    }

    {
        register s32 lowY;
        register s32 highY;
        register s32 floorBits;

        for (lowY = 0, floorBits = entry->Floor; !(floorBits & 1); lowY -= FLOOR_LEVEL) {
            floorBits >>= 1;
        }

        highY = -(((entry->Type >> 6) & 0x1F) * FLOOR_LEVEL) + (entry->Type >> 11) * -100;

        if ((u32)(start->vy - highY) < lowY - highY && (u32)(start->vz - entry->Z) < entry->D) {
            gScaLineCheckMask ^= 2;
            goto xy_ck;
        }
        if ((u32)(end->vy - highY) < lowY - highY && (u32)(end->vz - entry->Z) < entry->D) {
            gScaLineCheckMask ^= 2;
            goto xy_ck;
        }

        X = start->vz - entry->Z;
        Z = start->vy - highY;
        X2 = end->vz - entry->Z;
        Z2 = end->vy - highY;

        cross = (entry->D * Z - (lowY - highY) * X) ^ (entry->D * Z2 - (lowY - highY) * X2);

        X = entry->Z - start->vz;
        Z = highY - start->vy;
        X2 = entry->Z + entry->D - start->vz;
        Z2 = lowY;
        Z2 -= start->vy;

        cross &= ((start->vz - end->vz) * Z - (start->vy - end->vy) * X) ^
                   ((start->vz - end->vz) * Z2 - (start->vy - end->vy) * X2);

        if (cross < 0) {
            goto xy_ck;
        }

        X = start->vz - entry->Z;
        Z = lowY;
        Z -= start->vy;
        X2 = end->vz - entry->Z;

        cross = (entry->D * Z - (lowY - highY) * X) ^
                  (entry->D * (lowY - end->vy) - (lowY - highY) * X2);

        X = entry->Z - start->vz;
        Z = lowY;
        Z -= start->vy;
        X2 = entry->Z + entry->D - start->vz;
        Z2 = highY - start->vy;

        cross &= ((start->vz - end->vz) * Z - (start->vy - end->vy) * X) ^
                   ((start->vz - end->vz) * Z2 - (start->vy - end->vy) * X2);

        if (cross >= 0) {
            goto loop;
        }

xy_ck:
        if ((u32)(start->vy - highY) < lowY - highY && (u32)(start->vx - entry->X) < entry->W) {
            if (!gScaLineCheckMask) {
                goto loop;
            }
            goto hit;
        }
        if ((u32)(end->vy - highY) < lowY - highY && (u32)(end->vx - entry->X) < entry->W) {
            if (!gScaLineCheckMask) {
                goto loop;
            }
            goto hit;
        }

        X = start->vx - entry->X;
        Z = start->vy - highY;
        X2 = end->vx - entry->X;
        Z2 = end->vy - highY;

        cross = (entry->W * Z - (lowY - highY) * X) ^ (entry->W * Z2 - (lowY - highY) * X2);

        X = entry->X - start->vx;
        Z = highY - start->vy;
        X2 = entry->X + entry->W - start->vx;
        Z2 = lowY;
        Z2 -= start->vy;

        cross &= ((start->vx - end->vx) * Z - (start->vy - end->vy) * X) ^
                   ((start->vx - end->vx) * Z2 - (start->vy - end->vy) * X2);

        if (cross < 0) {
            goto hit;
        }

        X = start->vx - entry->X;
        Z = lowY;
        Z -= start->vy;
        X2 = end->vx - entry->X;

        cross = (entry->W * Z - (lowY - highY) * X) ^
                  (entry->W * (lowY - end->vy) - (lowY - highY) * X2);

        X = entry->X - start->vx;
        Z = lowY;
        Z -= start->vy;
        X2 = entry->X + entry->W - start->vx;
        Z2 = highY - start->vy;

        cross &= ((start->vx - end->vx) * Z - (start->vy - end->vy) * X) ^
                   ((start->vx - end->vx) * Z2 - (start->vy - end->vy) * X2);

        if (cross >= 0) {
            goto loop;
        }
    }

hit:
    return 1;
loop_end:
    return 0;
}
