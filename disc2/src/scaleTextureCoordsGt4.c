/* identical to scaleTextureCoordsGt4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Scales the UV coordinates of selected GT4 polygon pairs in a model work packet, adjusting them
 * around an origin UV by a timing/late divisor.
 */
void scaleTextureCoordsGt4(u8 *modelWork, u32 late, u32 originUv, u8 *polyIndexList) {
    u32 originV;
    u32 scaledV;
    u32 originU;
    u32 scaledU;
    u32 deltaU;
    u32 deltaV;
    u32 polyCount;
    u32 polyCountStart;
    u32 prevCount;
    u8 *poly;
    u8 *packetBase;

    originV = originUv >> 16;
    scaledV = (originV << 12) / late;
    originU = originUv & 0xFFFF;
    scaledU = (originU << 12) / late;
    polyCount = *polyIndexList++;
    packetBase = *(u8 **)(modelWork + 0x10);
    deltaV = scaledV >> 12;
    deltaV = originV - deltaV;
    deltaU = scaledU >> 12;
    deltaU = originU - deltaU;
    polyCountStart = polyCount;
    polyCount--;
    if (polyCountStart != 0) {
        do {
            poly = packetBase + (u32)*polyIndexList * 0x68;
            polyIndexList++;
            poly[0x0C] = ((poly[0x0C] << 12) / late >> 12) + deltaU;
            poly[0x0D] = ((poly[0x0D] << 12) / late >> 12) + deltaV;
            poly[0x18] = ((poly[0x18] << 12) / late >> 12) + deltaU;
            poly[0x19] = ((poly[0x19] << 12) / late >> 12) + deltaV;
            poly[0x24] = ((poly[0x24] << 12) / late >> 12) + deltaU;
            poly[0x25] = ((poly[0x25] << 12) / late >> 12) + deltaV;
            poly[0x30] = ((poly[0x30] << 12) / late >> 12) + deltaU;
            poly[0x31] = ((poly[0x31] << 12) / late >> 12) + deltaV;
            poly += 0x34;
            poly[0x0C] = ((poly[0x0C] << 12) / late >> 12) + deltaU;
            poly[0x0D] = ((poly[0x0D] << 12) / late >> 12) + deltaV;
            poly[0x18] = ((poly[0x18] << 12) / late >> 12) + deltaU;
            poly[0x19] = ((poly[0x19] << 12) / late >> 12) + deltaV;
            poly[0x24] = ((poly[0x24] << 12) / late >> 12) + deltaU;
            poly[0x25] = ((poly[0x25] << 12) / late >> 12) + deltaV;
            poly[0x30] = ((poly[0x30] << 12) / late >> 12) + deltaU;
            poly[0x31] = ((poly[0x31] << 12) / late >> 12) + deltaV;
            prevCount = polyCount;
            polyCount--;
        } while (prevCount != 0);
    }
}
