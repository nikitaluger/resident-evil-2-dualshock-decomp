extern s32 gStatusSpriteDrMovePrim[];
extern u8 gDrawBufferId[];
void buildDrMovePrim(s32 *arg0, s16 *arg1, s32 arg2, s32 arg3);

/**
 * Builds and links a status sprite primitive for an actor when its 0x100 status flag is set,
 * choosing the texture rectangle from the actor sprite index.
 */
void buildStatusSpritePrim(u8 *pActor) {
    s16 spriteRect[4];
    s32 *otEntry;
    s32 *prim;
    s32 texX;
    u16 flags;
    u32 spriteIndex;
    s32 texY;
    s32 tag;

    prim = gStatusSpriteDrMovePrim;
    flags = *(u16 *)(pActor + 0x10E);
    if (flags & 0x100) {
        spriteIndex = pActor[0x104];
        *(u16 *)(pActor + 0x10E) = flags & 0xFEFF;
        texY = 0;
        if (spriteIndex >= 0x10) {
            spriteIndex -= 0x10;
            texY = 0x100;
        }
        texX = spriteIndex << 6;
        spriteRect[0] = texX + 0x80;
        spriteRect[2] = 0x40;
        spriteRect[1] = texY;
        spriteRect[3] = 0x100;
        buildDrMovePrim(prim, spriteRect, texX + 0x40, texY);
        otEntry = (s32 *)((gDrawBufferId[0] << 6) + (&gDrawBufferId[0] - 0x3B0));
        tag = prim[0];
        tag &= 0xFF000000;
        prim[0] = tag | (*otEntry & 0xFFFFFF);
        *otEntry = (*otEntry & 0xFF000000) | ((s32)prim & 0xFFFFFF);
    }
}
