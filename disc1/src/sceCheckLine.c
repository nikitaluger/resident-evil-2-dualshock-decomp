extern u8 *pEnemy[];
s32 scaCheckLine(s32 *arg0, s32 *arg1, u16 arg2, u8 arg3);

/**
 * Checks SCA line collision between two enemies referenced by the SCE script and advances the script
 * pointer; returns true when the line is clear.
 */
u32 sceCheckLine(u8 *pSce) {
    u8 *data;
    u8 **enemy1;
    u8 **enemy2;
    s32 pos1[3];
    s32 pos2[3];
    u32 result;

    data = *(u8 **)(pSce + 0x1C);
    enemy1 = &pEnemy[data[1]];
    enemy2 = &pEnemy[data[2]];
    pos1[0] = *(s32 *)(*enemy1 + 0x38);
    pos1[1] = *(s32 *)(*enemy1 + 0x3C);
    pos1[2] = *(s32 *)(*enemy1 + 0x40);
    pos2[0] = *(s32 *)(*enemy2 + 0x38);
    pos2[1] = *(s32 *)(*enemy2 + 0x3C);
    pos2[2] = *(s32 *)(*enemy2 + 0x40);
    *(u8 **)(pSce + 0x1C) = *(u8 **)(pSce + 0x1C) + 6;
    result = scaCheckLine(pos1, pos2, *(u16 *)(data + 4), data[3]);
    return result == 0;
}
