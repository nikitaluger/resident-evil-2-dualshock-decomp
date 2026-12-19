/* identical to func_800352D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos352D8;

typedef struct {
    u32 Be_flg;
    u8 pad04[0x80];
    s32 posX; /* 0x84 */
    s32 posY; /* 0x88 */
    s32 posZ; /* 0x8C */
    u8 pad90[0x8];
    s16 size98; /* 0x98 */
    u16 size9A; /* 0x9A */
    u8 pad9C[2];
    u16 size9E; /* 0x9E */
    s16 nFloor; /* 0xA0 */
    s16 nFloor2; /* 0xA2 */
} Ent352D8;

s32 func_8008D2AC(s32, s32);

s32 func_800352F4(Pos352D8 *pos, Ent352D8 *a1, Ent352D8 *a2) {
    u32 flg1;
    u32 flg2;
    s32 sum;
    s32 dx;
    s32 dz;
    s32 dxsum;
    u32 r2;

    flg1 = a1->Be_flg;
    flg2 = a2->Be_flg;
    if (!((flg1 | flg2) & 2)) {
        if (!(flg1 & flg2 & 0x1000)) {
            sum = a1->size9A + a2->size9A;
            dx = a2->posX - (pos->x + a1->nFloor);
            dz = a2->posZ - (pos->z + a1->nFloor2);
            dxsum = dx + sum;
            r2 = sum * 2;
            if (r2 >= (u32)dxsum) {
                if (r2 >= (u32)(dz + sum)) {
                    if ((sum - func_8008D2AC((dx * dx) + (dz * dz), dx)) > 0) {
                        s32 dyRange;
                        s32 dy;

                        dyRange = a2->size9E + a1->size9E;
                        dy = a2->posY - (pos->y + a1->size98);
                        if (-dyRange < dy) {
                            if (dy < dyRange) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
