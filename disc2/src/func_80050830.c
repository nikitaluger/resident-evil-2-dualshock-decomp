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

extern void *D_800CE2DC;
extern s32 D_800C3B38;
extern u8 D_800A7370[];

#define FLOOR_LEVEL 0x708

u32 func_80050830(Vec16 *pV1, Vec16 *pV2, u32 Att, u32 Flg) {
    register SData *pSca_dat;
    SData *pSca_dat_end;
    register s32 X;
    register s32 Z;
    register s32 X2;
    register s32 Z2;
    register s32 Ck_work;
    s32 far_x;
    s32 far_z;

    pSca_dat = *(SData **)((u8 *)D_800CE2DC + 0x20);
    pSca_dat_end = pSca_dat + ((SHead *)pSca_dat)->Num;

loop:
    if (++pSca_dat == pSca_dat_end) {
        goto loop_end;
    }

    do {
        if (!(pSca_dat->Id & Att)) {
            goto loop;
        }
    } while (0);

    if (D_800A7370[pSca_dat->Id & 0xF]) {
        goto loop;
    }

    D_800C3B38 = 3;

    if ((u32)(pV1->vx - pSca_dat->X) < pSca_dat->W && (u32)(pV1->vz - pSca_dat->Z) < pSca_dat->D) {
        D_800C3B38 = 2;
        goto zy_ck;
    }
    if ((u32)(pV2->vx - pSca_dat->X) < pSca_dat->W &&
        (X2 = pV2->vz - pSca_dat->Z, X2 = (u32)X2 < pSca_dat->D)) {
        D_800C3B38 ^= 1;
        goto zy_ck;
    }

    X = pV1->vx - pSca_dat->X;
    Z = pV1->vz - pSca_dat->Z;
    X2 = pV2->vx - pSca_dat->X;
    Z2 = pV2->vz - pSca_dat->Z;

    Ck_work = (pSca_dat->W * Z - pSca_dat->D * X) ^ (pSca_dat->W * Z2 - pSca_dat->D * X2);

    X = pSca_dat->X - pV1->vx;
    Z = pSca_dat->Z - pV1->vz;
    far_x = pSca_dat->X + pSca_dat->W;
    X2 = far_x - pV1->vx;
    far_z = pSca_dat->Z + pSca_dat->D;
    Z2 = far_z - pV1->vz;

    Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vz - pV2->vz) * X) ^
               ((pV1->vx - pV2->vx) * Z2 - (pV1->vz - pV2->vz) * X2);

    if (Ck_work < 0) {
        goto zy_ck;
    }

    X = pV1->vx - pSca_dat->X;
    Z = pV1->vz;
    Z = (u32)Z - (u32)far_z;
    Z = -(u32)Z;
    X2 = pV2->vx - pSca_dat->X;

    Ck_work = (pSca_dat->W * Z - pSca_dat->D * X) ^ (pSca_dat->W * (far_z - pV2->vz) - pSca_dat->D * X2);

    X = pSca_dat->X - pV1->vx;
    Z = pV1->vz;
    Z = (u32)Z - (u32)far_z;
    Z = -(u32)Z;
    X2 = far_x - pV1->vx;
    Z2 = pSca_dat->Z - pV1->vz;

    Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vz - pV2->vz) * X) ^
               ((pV1->vx - pV2->vx) * Z2 - (pV1->vz - pV2->vz) * X2);

    if (Ck_work >= 0) {
        goto loop;
    }

zy_ck:
    if (!Flg) {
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

        if ((u32)(pV1->vy - High_y) < Low_y - High_y && (u32)(pV1->vz - pSca_dat->Z) < pSca_dat->D) {
            D_800C3B38 ^= 2;
            goto xy_ck;
        }
        if ((u32)(pV2->vy - High_y) < Low_y - High_y && (u32)(pV2->vz - pSca_dat->Z) < pSca_dat->D) {
            D_800C3B38 ^= 2;
            goto xy_ck;
        }

        X = pV1->vz - pSca_dat->Z;
        Z = pV1->vy - High_y;
        X2 = pV2->vz - pSca_dat->Z;
        Z2 = pV2->vy - High_y;

        Ck_work = (pSca_dat->D * Z - (Low_y - High_y) * X) ^ (pSca_dat->D * Z2 - (Low_y - High_y) * X2);

        X = pSca_dat->Z - pV1->vz;
        Z = High_y - pV1->vy;
        X2 = pSca_dat->Z + pSca_dat->D - pV1->vz;
        Z2 = Low_y;
        Z2 -= pV1->vy;

        Ck_work &= ((pV1->vz - pV2->vz) * Z - (pV1->vy - pV2->vy) * X) ^
                   ((pV1->vz - pV2->vz) * Z2 - (pV1->vy - pV2->vy) * X2);

        if (Ck_work < 0) {
            goto xy_ck;
        }

        X = pV1->vz - pSca_dat->Z;
        Z = Low_y;
        Z -= pV1->vy;
        X2 = pV2->vz - pSca_dat->Z;

        Ck_work = (pSca_dat->D * Z - (Low_y - High_y) * X) ^
                  (pSca_dat->D * (Low_y - pV2->vy) - (Low_y - High_y) * X2);

        X = pSca_dat->Z - pV1->vz;
        Z = Low_y;
        Z -= pV1->vy;
        X2 = pSca_dat->Z + pSca_dat->D - pV1->vz;
        Z2 = High_y - pV1->vy;

        Ck_work &= ((pV1->vz - pV2->vz) * Z - (pV1->vy - pV2->vy) * X) ^
                   ((pV1->vz - pV2->vz) * Z2 - (pV1->vy - pV2->vy) * X2);

        if (Ck_work >= 0) {
            goto loop;
        }

xy_ck:
        if ((u32)(pV1->vy - High_y) < Low_y - High_y && (u32)(pV1->vx - pSca_dat->X) < pSca_dat->W) {
            if (!D_800C3B38) {
                goto loop;
            }
            goto hit;
        }
        if ((u32)(pV2->vy - High_y) < Low_y - High_y && (u32)(pV2->vx - pSca_dat->X) < pSca_dat->W) {
            if (!D_800C3B38) {
                goto loop;
            }
            goto hit;
        }

        X = pV1->vx - pSca_dat->X;
        Z = pV1->vy - High_y;
        X2 = pV2->vx - pSca_dat->X;
        Z2 = pV2->vy - High_y;

        Ck_work = (pSca_dat->W * Z - (Low_y - High_y) * X) ^ (pSca_dat->W * Z2 - (Low_y - High_y) * X2);

        X = pSca_dat->X - pV1->vx;
        Z = High_y - pV1->vy;
        X2 = pSca_dat->X + pSca_dat->W - pV1->vx;
        Z2 = Low_y;
        Z2 -= pV1->vy;

        Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vy - pV2->vy) * X) ^
                   ((pV1->vx - pV2->vx) * Z2 - (pV1->vy - pV2->vy) * X2);

        if (Ck_work < 0) {
            goto hit;
        }

        X = pV1->vx - pSca_dat->X;
        Z = Low_y;
        Z -= pV1->vy;
        X2 = pV2->vx - pSca_dat->X;

        Ck_work = (pSca_dat->W * Z - (Low_y - High_y) * X) ^
                  (pSca_dat->W * (Low_y - pV2->vy) - (Low_y - High_y) * X2);

        X = pSca_dat->X - pV1->vx;
        Z = Low_y;
        Z -= pV1->vy;
        X2 = pSca_dat->X + pSca_dat->W - pV1->vx;
        Z2 = High_y - pV1->vy;

        Ck_work &= ((pV1->vx - pV2->vx) * Z - (pV1->vy - pV2->vy) * X) ^
                   ((pV1->vx - pV2->vx) * Z2 - (pV1->vy - pV2->vy) * X2);

        if (Ck_work >= 0) {
            goto loop;
        }
    }

hit:
    return 1;
loop_end:
    return 0;
}
