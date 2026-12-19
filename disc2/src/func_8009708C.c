/* identical to func_800970D4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct Entry5 {
    u8 unk00;
    s8 unk01;
    u8 unk02;
    u8 unk03;
    s8 unk04;
} Entry5;
typedef struct Entry8 {
    u8 unk00;
    u8 pad01[3];
    u8 *unk04;
} Entry8;
typedef struct PadObj2 {
    s16 *unk00;
    Entry5 *unk04;
    Entry8 *unk08;
    u8 pad0C[0x30];
    u8 *unk3C;
    u8 pad40[6];
    u8 unk46;
    u8 unk47;
    u8 unk48;
    s8 unk49;
    u8 pad4A[0x99];
    u8 unkE3;
    u8 padE4[5];
    u8 unkE9;
    u8 unkEA;
} PadObj2;
extern u8 *D_800C4080;
s32 func_8009708C(PadObj2 *arg0) {
    s32 i;
    u8 *src;
    Entry8 *e;
    u8 *dst;
    u8 temp;
    u8 **pD;
    switch (arg0->unk46) {
    case 2:
        arg0->unk00[arg0->unk47] = arg0->unk3C[5] + (arg0->unk3C[4] << 8);
        arg0->unk47++;
        if ((u8)arg0->unk47 >= arg0->unkE3) {
            arg0->unk47 = 0;
            return 1;
        }
        return 0;
    case 3:
        {
            Entry5 *e5 = arg0->unk04 + arg0->unk47;
            e5->unk00 = arg0->unk3C[4];
            e5->unk01 = arg0->unk3C[5] & 0x7F;
            e5->unk02 = arg0->unk3C[6];
            e5->unk03 = arg0->unk3C[7];
            { s32 t = arg0->unk3C[5]; e5->unk04 = t >> 7; }
        }
        arg0->unk47++;
        if ((u8)arg0->unk47 >= arg0->unkE9) {
            arg0->unk47 = 0;
            arg0->unk48 = 0;
            goto ret1;
        }
        return 0;
    case 4:
        e = arg0->unk08 + arg0->unk47;
        if (arg0->unk48 == 0) {
            i = 3;
            temp = arg0->unk3C[4];
            arg0->unk48 = temp;
            e->unk00 = temp;
            src = arg0->unk3C + 5;
            if (arg0->unk47 == 0) {
                dst = (u8 *)(arg0->unk08 + arg0->unkEA);
            } else {
                dst = (e - 1)->unk04 + (((e - 1)->unk00 + 3) & 0x1FC);
            }
            e->unk04 = dst;
            D_800C4080 = dst;
        } else {
            src = arg0->unk3C + 2;
            i = 6;
        }
        if (--i != -1) {
            pD = &D_800C4080;
            do {
                u8 *dp;
                if (arg0->unk48 == 0) break;
                dp = *pD;
                *dp = *src++;
                *pD = dp + 1;
                arg0->unk48--;
            } while (--i != -1);
        }
        if (arg0->unk48 != 0) {
            return 0;
        }
        arg0->unk47++;
        if ((u8)arg0->unk47 < arg0->unkEA) {
            arg0->unk48 = 0;
        } else {
            arg0->unk49 = 6;
            arg0->unk46 = 0xFE;
            return 0;
        }
        return 0;
    }
ret1:
    return 1;
}
