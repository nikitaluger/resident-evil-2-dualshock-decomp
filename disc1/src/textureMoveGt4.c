/**
 * Adjusts UV coordinates for a list of GT4 polygon pairs using a timing divisor and a packed U/V
 * offset.
 */
void textureMoveGt4(u8 *work, u32 late, u32 uvOffset, u8 *polyList) {
    u32 vOffset;
    u32 vScaled;
    u32 uOffset;
    u32 uScaled;
    u32 uDelta;
    u32 vDelta;
    u32 polyCount;
    u32 remaining;
    u32 prevCount;
    u8 *prim;
    u8 *primBase;

    vOffset = uvOffset >> 16;
    vScaled = (vOffset << 12) / late;
    uOffset = uvOffset & 0xFFFF;
    uScaled = (uOffset << 12) / late;
    polyCount = *polyList++;
    primBase = *(u8 **)(work + 0x10);
    vDelta = vScaled >> 12;
    vDelta = vOffset - vDelta;
    uDelta = uScaled >> 12;
    uDelta = uOffset - uDelta;
    remaining = polyCount;
    polyCount--;
    if (remaining != 0) {
        do {
            prim = primBase + (u32)*polyList * 0x68;
            polyList++;
            prim[0x0C] = ((prim[0x0C] << 12) / late >> 12) + uDelta;
            prim[0x0D] = ((prim[0x0D] << 12) / late >> 12) + vDelta;
            prim[0x18] = ((prim[0x18] << 12) / late >> 12) + uDelta;
            prim[0x19] = ((prim[0x19] << 12) / late >> 12) + vDelta;
            prim[0x24] = ((prim[0x24] << 12) / late >> 12) + uDelta;
            prim[0x25] = ((prim[0x25] << 12) / late >> 12) + vDelta;
            prim[0x30] = ((prim[0x30] << 12) / late >> 12) + uDelta;
            prim[0x31] = ((prim[0x31] << 12) / late >> 12) + vDelta;
            prim += 0x34;
            prim[0x0C] = ((prim[0x0C] << 12) / late >> 12) + uDelta;
            prim[0x0D] = ((prim[0x0D] << 12) / late >> 12) + vDelta;
            prim[0x18] = ((prim[0x18] << 12) / late >> 12) + uDelta;
            prim[0x19] = ((prim[0x19] << 12) / late >> 12) + vDelta;
            prim[0x24] = ((prim[0x24] << 12) / late >> 12) + uDelta;
            prim[0x25] = ((prim[0x25] << 12) / late >> 12) + vDelta;
            prim[0x30] = ((prim[0x30] << 12) / late >> 12) + uDelta;
            prim[0x31] = ((prim[0x31] << 12) / late >> 12) + vDelta;
            prevCount = polyCount;
            polyCount--;
        } while (prevCount != 0);
    }
}
