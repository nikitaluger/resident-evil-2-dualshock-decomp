struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
void ApplyMatrixSV(s32 *arg0, struct SVECTOR *arg1, struct SVECTOR *arg2);
void RotMatrixY(s16 arg0, s32 *arg1);

/**
 * Transforms a kage (shadow) work offset by the entity's Y direction and places it at the entity
 * position and ground height; clears or sets the active flag based on disable.
 */
void MulKage(u8 *kageWork, s16 groundY, s16 dirY, u32 disable) {
    s32 rotMatrix[8];
    struct SVECTOR offsetVec;
    struct SVECTOR rotatedVec;
    s32 offsetX;
    s16 offsetZ;

    if ((kageWork == 0) || (kageWork[0x0E] == 0)) {
        return;
    }
    rotMatrix[0] = 0x1000;
    rotMatrix[1] = 0;
    rotMatrix[2] = 0x1000;
    rotMatrix[3] = 0;
    rotMatrix[4] = 0x1000;
    RotMatrixY(dirY, rotMatrix);
    offsetX = *(s16 *)(kageWork + 0);
    offsetZ = *(u16 *)(kageWork + 2);
    *(s32 *)&offsetVec.vx = offsetX;
    offsetVec.vz = offsetZ;
    ApplyMatrixSV(rotMatrix, &offsetVec, &rotatedVec);
    *(s16 *)(kageWork + 0x10) = dirY;
    *(s16 *)(kageWork + 8) = rotatedVec.vx + *(s32 *)*(u8 **)(kageWork + 0x14);
    *(s16 *)(kageWork + 0x0A) = groundY;
    *(s16 *)(kageWork + 0x0C) = rotatedVec.vz + *(s32 *)(*(u8 **)(kageWork + 0x14) + 8);
    kageWork[0x0E] |= 4;
    if (disable) {
        kageWork[0x0E] &= ~4;
    }
}
