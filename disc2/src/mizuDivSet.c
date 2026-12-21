/* identical to func_800582F0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 mizuU0[];
extern u8 mizuV0[];
extern u8 mizuU1[];
extern u8 mizuV1[];
extern u8 mizuU2[];
extern u8 mizuV2[];
extern u8 mizuU3[];
extern u8 mizuV3[];
extern u8 gWorkAllocPtr[];
extern u8 *g_mizuPrimBase;
extern u8 gMizuDivCount;

/**
 * Builds the water (mizu) surface cell templates for the divisions requested by the command stream at
 * work->0x1C. Each division gets 13 rows of two textured Gouraud quads (PolyGt4) whose corner UVs come
 * from the 13-frame mizu U/V tables, allocated from the shared work arena; the base and division count
 * are published for SubdivideMizuCellForTarget. Returns 1 when cells were created.
 */
void *mizuDivSet(void *work) {
    u8 *prim;
    s32 uvIndex;
    s32 quad;
    s32 frame;
    s32 divCount;
    u8 *primTail;
    u8 *ptr;

    ptr = *(u8 **)((u8 *)work + 0x1C);
    divCount = ptr[1];
    gMizuDivCount = divCount;
    if (divCount != 0) {
        u8 **allocPtr = &gWorkAllocPtr;
        ptr = *allocPtr;
        prim = ptr;
        g_mizuPrimBase = prim;
        *allocPtr = prim + (divCount * 0x548);
        do {
            frame = 0;
loop_3:
            quad = 2;
            do { uvIndex = frame * 8; } while (0);
            primTail = prim + 0x31;
loop_4:
            do {
            do {
                u8 val;
                *(s32 *)prim = 0x0C000000;
                *(s32 *)(primTail - 0x2D) = 0x3E808080;
                *(s8 *)(primTail - 0x25) = (s8)((mizuU0[uvIndex] * 0x7F) / 18);
                val = mizuV0[uvIndex];
                *(s32 *)(primTail - 0x21) = 0x808080;
                *(s8 *)(primTail - 0x24) = (s8)(val * 7);
                *(s8 *)(primTail - 0x19) = (s8)((mizuU1[uvIndex] * 0x7F) / 18);
                val = mizuV1[uvIndex];
                *(s32 *)(primTail - 0x15) = 0x808080;
                *(s8 *)(primTail - 0x18) = (s8)(val * 7);
                *(s8 *)(primTail - 0xD) = (s8)((mizuU2[uvIndex] * 0x7F) / 18);
                val = mizuV2[uvIndex];
                *(s32 *)(primTail - 9) = 0x808080;
                *(s8 *)(primTail - 0xC) = (s8)(val * 7);
                prim += 0x34;
                *(s8 *)(primTail - 1) = (s8)((mizuU3[uvIndex] * 0x7F) / 18);
                quad -= 1;
                *(s8 *)(primTail + 0) = (s8)(mizuV3[uvIndex] * 7);
                primTail += 0x34;
            } while (0);
            } while (0);
            if (quad != 0) {
                goto loop_4;
            }
            frame += 1;
            if (frame < 0xD) {
                goto loop_3;
            }
            divCount -= 1;
        } while (divCount != 0);
        do { *(u8 **)((u8 *)work + 0x1C) += 2; } while (0);
        return (void *)1;
    }
    return ptr;
}
