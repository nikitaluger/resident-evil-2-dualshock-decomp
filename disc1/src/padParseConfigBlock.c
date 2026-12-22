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
extern u8 *gPadConfigWritePtr;

/**
 * Parses one pad configuration data block from the input buffer according to the current parse mode.
 * Returns 1 when the current block completes, 0 when more bytes/entries remain.
 */
s32 padParseConfigBlock(PadObj2 *pad) {
    s32 i;
    u8 *src;
    Entry8 *entry8;
    u8 *dst;
    u8 temp;
    u8 **dstPtr;
    switch (pad->unk46) {
    case 2:
        pad->unk00[pad->unk47] = pad->unk3C[5] + (pad->unk3C[4] << 8);
        pad->unk47++;
        if ((u8)pad->unk47 >= pad->unkE3) {
            pad->unk47 = 0;
            return 1;
        }
        return 0;
    case 3:
        {
            Entry5 *entry5 = pad->unk04 + pad->unk47;
            entry5->unk00 = pad->unk3C[4];
            entry5->unk01 = pad->unk3C[5] & 0x7F;
            entry5->unk02 = pad->unk3C[6];
            entry5->unk03 = pad->unk3C[7];
            { s32 t = pad->unk3C[5]; entry5->unk04 = t >> 7; }
        }
        pad->unk47++;
        if ((u8)pad->unk47 >= pad->unkE9) {
            pad->unk47 = 0;
            pad->unk48 = 0;
            goto ret1;
        }
        return 0;
    case 4:
        entry8 = pad->unk08 + pad->unk47;
        if (pad->unk48 == 0) {
            i = 3;
            temp = pad->unk3C[4];
            pad->unk48 = temp;
            entry8->unk00 = temp;
            src = pad->unk3C + 5;
            if (pad->unk47 == 0) {
                dst = (u8 *)(pad->unk08 + pad->unkEA);
            } else {
                dst = (entry8 - 1)->unk04 + (((entry8 - 1)->unk00 + 3) & 0x1FC);
            }
            entry8->unk04 = dst;
            gPadConfigWritePtr = dst;
        } else {
            src = pad->unk3C + 2;
            i = 6;
        }
        if (--i != -1) {
            dstPtr = &gPadConfigWritePtr;
            do {
                u8 *dp;
                if (pad->unk48 == 0) break;
                dp = *dstPtr;
                *dp = *src++;
                *dstPtr = dp + 1;
                pad->unk48--;
            } while (--i != -1);
        }
        if (pad->unk48 != 0) {
            return 0;
        }
        pad->unk47++;
        if ((u8)pad->unk47 < pad->unkEA) {
            pad->unk48 = 0;
        } else {
            pad->unk49 = 6;
            pad->unk46 = 0xFE;
            return 0;
        }
        return 0;
    }
ret1:
    return 1;
}
