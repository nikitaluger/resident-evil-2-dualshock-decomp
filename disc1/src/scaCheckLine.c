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

extern void *gCurrentRoom;
extern s32 gScaLineCrossMask;
extern u8 gScaIgnoreFlags[];

#define FLOOR_LEVEL 0x708

/* SCA line-segment collision: walks the room's SCA rectangle table and returns 1 when the segment from pStart to pEnd intersects one whose Id matches idMask, optionally checking vertical extent when heightCheck is set. */ u32 scaCheckLine(Vec16 *pStart, Vec16 *pEnd, u32 idMask, u32 heightCheck) {
    register SData *pSca_dat;
    SData *pSca_dat_end;
    register s32 X;
    register s32 Z;
    register s32 X2;
    register s32 Z2;
    register s32 Ck_work;
    s32 far_x;
    s32 far_z;

    pSca_dat = *(SData **)((u8 *)gCurrentRoom + 0x20);
    pSca_dat_end = pSca_dat + ((SHead *)pSca_dat)->Num;

loop:
    if (++pSca_dat == pSca_dat_end) {
        goto loop_end;
    }

    do {
        if (!(pSca_dat->Id & idMask)) {
            goto loop;
        }
    } while (0);

    if (gScaIgnoreFlags[pSca_dat->Id & 0xF]) {
        goto loop;
    }

    gScaLineCrossMask = 3;

    if ((u32)(pStart->vx - pSca_dat->X) < pSca_dat->W && (u32)(pStart->vz - pSca_dat->Z) < pSca_dat->D) {
        gScaLineCrossMask = 2;
        goto zy_ck;
    }
    if ((u32)(pEnd->vx - pSca_dat->X) < pSca_dat->W &&
        (X2 = pEnd->vz - pSca_dat->Z, X2 = (u32)X2 < pSca_dat->D)) {
        gScaLineCrossMask ^= 1;
        goto zy_ck;
    }

    X = pStart->vx - pSca_dat->X;
    Z = pStart->vz - pSca_dat->Z;
    X2 = pEnd->vx - pSca_dat->X;
    Z2 = pEnd->vz - pSca_dat->Z;

    Ck_work = (pSca_dat->W * Z - pSca_dat->D * X) ^ (pSca_dat->W * Z2 - pSca_dat->D * X2);

    X = pSca_dat->X - pStart->vx;
    Z = pSca_dat->Z - pStart->vz;
    far_x = pSca_dat->X + pSca_dat->W;
    X2 = far_x - pStart->vx;
    far_z = pSca_dat->Z + pSca_dat->D;
    Z2 = far_z - pStart->vz;

    Ck_work &= ((pStart->vx - pEnd->vx) * Z - (pStart->vz - pEnd->vz) * X) ^
               ((pStart->vx - pEnd->vx) * Z2 - (pStart->vz - pEnd->vz) * X2);

    if (Ck_work < 0) {
        goto zy_ck;
    }

    X = pStart->vx - pSca_dat->X;
    Z = pStart->vz;
    Z = (u32)Z - (u32)far_z;
    Z = -(u32)Z;
    X2 = pEnd->vx - pSca_dat->X;

    Ck_work = (pSca_dat->W * Z - pSca_dat->D * X) ^ (pSca_dat->W * (far_z - pEnd->vz) - pSca_dat->D * X2);

    X = pSca_dat->X - pStart->vx;
    Z = pStart->vz;
    Z = (u32)Z - (u32)far_z;
    Z = -(u32)Z;
    X2 = far_x - pStart->vx;
    Z2 = pSca_dat->Z - pStart->vz;

    Ck_work &= ((pStart->vx - pEnd->vx) * Z - (pStart->vz - pEnd->vz) * X) ^
               ((pStart->vx - pEnd->vx) * Z2 - (pStart->vz - pEnd->vz) * X2);

    if (Ck_work >= 0) {
        goto loop;
    }

zy_ck:
    if (!heightCheck) {
        goto hit;
    }

    {
        register s32 Low_y;
        register s32 High_y;
        register s32 Tmp_floor;

        for (Low_y = 0, Tmp_floor = pSca_dat->Floor; !(Tmp_floor & 1); Low_y -= FLOOR_LEVEL) {
            Tmp_floor >>= 1;
        }

        High_y = -(((pSca_dat->Type >> 6) & 0x1F) * FLOOR_LEVEL) + (pSca_dat->Type >> 11) * -100;

        if ((u32)(pStart->vy - High_y) < Low_y - High_y && (u32)(pStart->vz - pSca_dat->Z) < pSca_dat->D) {
            gScaLineCrossMask ^= 2;
            goto xy_ck;
        }
        if ((u32)(pEnd->vy - High_y) < Low_y - High_y && (u32)(pEnd->vz - pSca_dat->Z) < pSca_dat->D) {
            gScaLineCrossMask ^= 2;
            goto xy_ck;
        }

        X = pStart->vz - pSca_dat->Z;
        Z = pStart->vy - High_y;
        X2 = pEnd->vz - pSca_dat->Z;
        Z2 = pEnd->vy - High_y;

        Ck_work = (pSca_dat->D * Z - (Low_y - High_y) * X) ^ (pSca_dat->D * Z2 - (Low_y - High_y) * X2);

        X = pSca_dat->Z - pStart->vz;
        Z = High_y - pStart->vy;
        X2 = pSca_dat->Z + pSca_dat->D - pStart->vz;
        Z2 = Low_y;
        Z2 -= pStart->vy;

        Ck_work &= ((pStart->vz - pEnd->vz) * Z - (pStart->vy - pEnd->vy) * X) ^
                   ((pStart->vz - pEnd->vz) * Z2 - (pStart->vy - pEnd->vy) * X2);

        if (Ck_work < 0) {
            goto xy_ck;
        }

        X = pStart->vz - pSca_dat->Z;
        Z = Low_y;
        Z -= pStart->vy;
        X2 = pEnd->vz - pSca_dat->Z;

        Ck_work = (pSca_dat->D * Z - (Low_y - High_y) * X) ^
                  (pSca_dat->D * (Low_y - pEnd->vy) - (Low_y - High_y) * X2);

        X = pSca_dat->Z - pStart->vz;
        Z = Low_y;
        Z -= pStart->vy;
        X2 = pSca_dat->Z + pSca_dat->D - pStart->vz;
        Z2 = High_y - pStart->vy;

        Ck_work &= ((pStart->vz - pEnd->vz) * Z - (pStart->vy - pEnd->vy) * X) ^
                   ((pStart->vz - pEnd->vz) * Z2 - (pStart->vy - pEnd->vy) * X2);

        if (Ck_work >= 0) {
            goto loop;
        }

xy_ck:
        if ((u32)(pStart->vy - High_y) < Low_y - High_y && (u32)(pStart->vx - pSca_dat->X) < pSca_dat->W) {
            if (!gScaLineCrossMask) {
                goto loop;
            }
            goto hit;
        }
        if ((u32)(pEnd->vy - High_y) < Low_y - High_y && (u32)(pEnd->vx - pSca_dat->X) < pSca_dat->W) {
            if (!gScaLineCrossMask) {
                goto loop;
            }
            goto hit;
        }

        X = pStart->vx - pSca_dat->X;
        Z = pStart->vy - High_y;
        X2 = pEnd->vx - pSca_dat->X;
        Z2 = pEnd->vy - High_y;

        Ck_work = (pSca_dat->W * Z - (Low_y - High_y) * X) ^ (pSca_dat->W * Z2 - (Low_y - High_y) * X2);

        X = pSca_dat->X - pStart->vx;
        Z = High_y - pStart->vy;
        X2 = pSca_dat->X + pSca_dat->W - pStart->vx;
        Z2 = Low_y;
        Z2 -= pStart->vy;

        Ck_work &= ((pStart->vx - pEnd->vx) * Z - (pStart->vy - pEnd->vy) * X) ^
                   ((pStart->vx - pEnd->vx) * Z2 - (pStart->vy - pEnd->vy) * X2);

        if (Ck_work < 0) {
            goto hit;
        }

        X = pStart->vx - pSca_dat->X;
        Z = Low_y;
        Z -= pStart->vy;
        X2 = pEnd->vx - pSca_dat->X;

        Ck_work = (pSca_dat->W * Z - (Low_y - High_y) * X) ^
                  (pSca_dat->W * (Low_y - pEnd->vy) - (Low_y - High_y) * X2);

        X = pSca_dat->X - pStart->vx;
        Z = Low_y;
        Z -= pStart->vy;
        X2 = pSca_dat->X + pSca_dat->W - pStart->vx;
        Z2 = High_y - pStart->vy;

        Ck_work &= ((pStart->vx - pEnd->vx) * Z - (pStart->vy - pEnd->vy) * X) ^
                   ((pStart->vx - pEnd->vx) * Z2 - (pStart->vy - pEnd->vy) * X2);

        if (Ck_work >= 0) {
            goto loop;
        }
    }

hit:
    return 1;
loop_end:
    return 0;
}
