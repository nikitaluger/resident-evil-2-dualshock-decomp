/* identical to func_8005550C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gIdentityMatrix[];
extern u8 gGpuWork[];
extern u8 *gPartsTable;

/* Sets up a SCE object's super (parent) matrix pointer based on type bits (identity / parts-table entry / object-array entry / fixed table entry), then copies position and rotation from the source record into the target and advances the source pointer by 0x10 */ s32 setupSceSuperMatrix(u8 *obj) {
    u8 *srcRec;
    u8 *tgtRec;
    u8 *gameWorkBase;
    u8 *matrixPtr;
    u32 typeByte;
    u32 indexByte;
    s32 x;
    s32 y;
    s32 z;

    gameWorkBase = gGpuWork;
    srcRec = *(u8 **)(obj + 0x1C);
    tgtRec = *(u8 **)(obj + 0x154);
    typeByte = srcRec[2];
    indexByte = srcRec[3];

    switch (typeByte & 0xC0) {
    case 0x00:
        *(u8 **)(tgtRec + 0x80) = gIdentityMatrix;
        break;
    case 0x40:
        if (indexByte & 0x80) {
            matrixPtr = gPartsTable + (indexByte & 0x7F) * 0xAC + 0x48;
        } else {
            matrixPtr = gameWorkBase + 0x3A34;
        }
        *(u8 **)(tgtRec + 0x80) = matrixPtr;
        break;
    case 0x80:
        if (indexByte & 0x80) {
            *(u8 **)(tgtRec + 0x80) = (u8 *)(*(s32 *)(*(s32 *)(gameWorkBase + typeByte * 4 + 0x3A2C) + 0x198) + (indexByte & 0x7F) * 0xAC + 0x48);
        } else {
            *(u8 **)(tgtRec + 0x80) = (u8 *)(*(s32 *)(gameWorkBase + typeByte * 4 + 0x3A2C) + 0x24);
        }
        break;
    case 0xC0:
        *(u8 **)(tgtRec + 0x80) = (u8 *)(gameWorkBase + (typeByte * 0x1F8 + 0xFFFEC73C)) + 0x54;
        break;
    }
    x = *(s16 *)(srcRec + 4);
    y = *(s16 *)(srcRec + 6);
    z = *(s16 *)(srcRec + 8);
    *(s32 *)(tgtRec + 0x38) = x;
    *(s32 *)(tgtRec + 0x3C) = y;
    *(s32 *)(tgtRec + 0x40) = z;
    x = *(s16 *)(srcRec + 0xA);
    y = *(s16 *)(srcRec + 0xC);
    z = *(s16 *)(srcRec + 0xE);
    *(s16 *)(tgtRec + 0x74) = x;
    *(s16 *)(tgtRec + 0x76) = y;
    *(s16 *)(tgtRec + 0x78) = z;
    *(u8 **)(obj + 0x1C) = srcRec + 0x10;
    return 1;
}
