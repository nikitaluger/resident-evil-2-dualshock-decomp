extern u8 g_omLockCount[];
void ccSetSpritePolyClut(u32 arg0, u8 *arg1);
void setCcTexturePage(u32 arg0, u8 *arg1);

/**
 * Refreshes active CC sprite parts by updating CLUT or texture page when a part
 * is flagged for a texture refresh during room initialization.
 */
void refreshCcSpriteTextures(void) {
    volatile s32 Rsv[2];
    u32 count;
    u32 i;
    u8 *part;
    u8 flags;
    u8 *countPtr;

    countPtr = g_omLockCount;
    count = *countPtr;
    i = 0;
    if (count != 0) {
        part = countPtr - 0x8EA;
        do {
            flags = *part;
            if ((flags & 0x80) != 0) {
                ccSetSpritePolyClut(i, part);
            } else if ((flags & 0x40) != 0) {
                setCcTexturePage(i, part);
            }
            i++;
            part += 0x4C;
        } while (i < count);
    }
}
