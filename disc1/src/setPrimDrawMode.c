/* Writes a draw-mode GPU primitive into prim: tag length byte at offset 3, then the mode word 0xE1000000 | (dtd?0x200:0) | (dfe?0x400:0) | (tpage & 0x9FF). */ void setPrimDrawMode(void *prim, s32 dfe, s32 dtd, s32 tpage) {
    *(s8 *)((s8 *)prim + 3) = 1;
    *(s32 *)((s8 *)prim + 4) = 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}
