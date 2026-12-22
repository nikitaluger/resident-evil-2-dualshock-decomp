s32 setModelPrimLangBits();
extern u8 gPartsSwapPairs[];
extern u8 gPartsSwapNew[];
typedef struct { s32 w[8]; } ModelBlock;
typedef struct ModelPart {
    s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14;
    ModelBlock blk;
    s32 pad38[14];
    s32 f70; s32 f74;
    s32 pad78[3];
    s16 f84; s16 pad86;
    s32 pad88[3];
    s32 f94; s32 pad98[5];
} ModelPart;
typedef struct ModelAux { char pad[0xE]; s8 fE; } ModelAux;
typedef struct ModelWork {
    char pad0[0x10C];
    s16 pad10C; u16 flags; u16 pad110;
    char pad112[0x16C - 0x112];
    ModelAux *aux;
    char pad170[0x198 - 0x170];
    ModelPart *parts;
} ModelWork;

/**
 * Rebuilds a group of model parts using the fixed pair table at gPartsSwapPairs.
 * When the work's 0x03000000 flag is set it copies each paired part's transform
 * back and clears a flag; otherwise it swaps each pair's transform, resets the
 * source part and re-applies its render attributes. It also snaps some work
 * fields from a backup area when bit 0x800 is set.
 */
void rebuildModelParts(ModelWork *arg) {
    ModelPart *partA; ModelPart *partB; s32 prev; s32 pair; s32 tblIdx; s32 swap;
    arg->aux->fE = 0;
    *(s32 *)((char *)arg->parts + 0xF74) = 0;
    if (arg->flags & 0x800) {
        ModelPart *base; base = arg->parts;
        *(s32 *)((char *)base + 0xF74) = 0;
        *(s32 *)((char *)base + 0x764) = 1;
        *(s32 *)((char *)base + 0x76C) = *(s32 *)((char *)base + 0xF7C);
        *(s32 *)((char *)base + 0x774) = *(s32 *)((char *)base + 0xF84);
        *(s32 *)((char *)base + 0x770) = *(s32 *)((char *)base + 0xF80);
        *(s32 *)((char *)base + 0x778) = *(s32 *)((char *)base + 0xF88);
    }
    pair = 7;
    if (*(s32 *)((char *)arg + 0x10C) & 0x03000000) {
        do {
            pair -= 1;
            tblIdx = pair * 2;
            partB = &arg->parts[gPartsSwapNew[tblIdx]];
            partA = &arg->parts[gPartsSwapPairs[tblIdx]];
            partA->f8 = partB->f8;
            partA->f10 = partB->f10;
            partA->fC = partB->fC;
            partA->f14 = partB->f14;
            partB->f0 = 0;
        } while (pair != 0);
        arg->flags &= 0xFCFF;
        return;
    }
    do {
        prev = pair - 1;
        pair = prev * 2;
        partA = &arg->parts[gPartsSwapPairs[pair]];
        partB = &arg->parts[gPartsSwapNew[pair]];
        setModelPrimLangBits((s32)((char *)partA + 4), 1, pair);
        setModelPrimLangBits((s32)((char *)partB + 4), 1);
        swap = partA->f8; partA->f8 = partB->f8; partB->f8 = swap;
        swap = partA->f10; partA->f10 = partB->f10; partB->f10 = swap;
        swap = partA->fC; partA->fC = partB->fC; partB->fC = swap;
        swap = partA->f14; partA->f14 = partB->f14; partB->f14 = swap;
        partB->f74 = partA->f74;
        partB->f94 = partA->f94;
        partB->blk = partA->blk;
        pair = prev;
        partA->f84 = 0;
        partA->f70 = 0;
        partA->f4 |= 2;
    } while (pair != 0);
}
