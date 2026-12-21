extern s32 gAtanTable;

/**
 * Fixed-point arctangent of y via a 12-stage CORDIC rotation.
 *
 * The 42-word local holds three 14-word rows: X, Y and Z. X starts at the
 * 0x1000 unit scale, Y at the input and Z at zero. Each stage rotates the
 * vector by the matching gAtanTable angle, choosing the direction from the
 * sign of Y, and the accumulated angle in Z is returned.
 */
s32 atanFixed(s32 y) {
    s32 cordic[42];
    s32 *pYNext;
    s32 *pAtan;
    s32 *pZNext;
    s32 yi;
    s32 stage;
    s32 *pX;

    stage = 0;
    pZNext = &cordic[29];
    pAtan = &gAtanTable;
    pYNext = &cordic[15];
    pX = cordic;
    cordic[0] = 0x1000;
    cordic[14] = y;
    cordic[28] = 0;
__repair_rows:
    {
        yi = *(s32 *)((u8 *)pX + 0x38);
        if (yi < 0) {
            *(s32 *)((u8 *)pX + 4) = *(s32 *)pX - (yi >> stage);
            *pYNext = *(s32 *)((u8 *)pX + 0x38) + (*(s32 *)pX >> stage);
            *pZNext = *(s32 *)((u8 *)pX + 0x70) - *pAtan;
        } else {
            *(s32 *)((u8 *)pX + 4) = *(s32 *)pX + (yi >> stage);
            *pYNext = *(s32 *)((u8 *)pX + 0x38) - (*(s32 *)pX >> stage);
            *pZNext = *(s32 *)((u8 *)pX + 0x70) + *pAtan;
        }
        pZNext += 1;
        pAtan += 1;
        pYNext += 1;
        stage += 1;
        pX += 1;
        if (stage < 0xC) {
            goto __repair_rows;
        }
    }
    return cordic[40];
}
