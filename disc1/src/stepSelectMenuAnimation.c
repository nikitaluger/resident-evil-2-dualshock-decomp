extern s32 D_800CFE14;
extern u8 gSelectMenuFlags[];
s32 rsin(s32 arg0);
s32 rcos(s32 arg0);

/** Advances the four rotating select-menu entries by one frame. Each entry eases
 *  two angle pairs toward their targets: the first pair (u32, one full turn is
 *  0x1000) also feeds a scaled sin/cos matrix pair, the second pair (s16) uses a
 *  step stored in the entry. Bit 0 of the menu flag byte is cleared once both
 *  pairs of an entry have settled. */
void stepSelectMenuAnimation(void) {
    u32 angleX;
    u32 targetX;
    u32 angleX2;
    u32 nextX;
    u32 i;
    u8 *entry;
    s16 angleY;
    s16 targetY;
    u8 *entryBase;
    u8 *menuFlags;

    entryBase = (u8 *)(D_800CFE14 + 0x76);
    for (i = 0; i < 4U; i++) {
        entry = entryBase + i * 0x248;
        angleX = *(u32 *)(entry + 0x17A);
        targetX = *(u32 *)(entry + 0x17E);
        if (angleX == targetX) {
            if (targetX == 0x1000) {
                *(u32 *)(entry + 0x17A) = 0;
                *(u32 *)(entry + 0x17E) = 0;
            }
            menuFlags = gSelectMenuFlags;
            *menuFlags &= 0xFE;
        } else {
            if ((angleX >= 0xC00U) && (targetX == 0)) {
                *(u32 *)(entry + 0x17E) = 0x1000;
            }
            if ((*(u32 *)(entry + 0x17A) == 0) && (*(u32 *)(entry + 0x17E) >= 0xC00U)) {
                *(u32 *)(entry + 0x17A) = 0x1000;
            }
            angleX2 = *(u32 *)(entry + 0x17A);
            nextX = (angleX2 >= *(u32 *)(entry + 0x17E)) ? (angleX2 - 0x40) : (angleX2 + 0x40);
            *(u32 *)(entry + 0x17A) = nextX;
            *(s32 *)(entry - 0x3E) = (rsin(*(volatile s32 *)(entry + 0x17A)) * 0x8CA) >> 0xC;
            *(s32 *)(entry - 0x36) = (rcos(*(volatile s32 *)(entry + 0x17A)) * 0x8CA) >> 0xC;
        }
        angleY = *(s16 *)(entry + 0);
        targetY = *(s16 *)(entry + 0xE8);
        if (angleY == targetY) {
            if (angleY == 0x1000) {
                *(s16 *)(entry + 0) = 0;
                *(s16 *)(entry + 0xE8) = 0;
            }
            *(s16 *)(entry + 0xD0) = 0;
        } else {
            if ((targetY == 0) && (angleY >= 0xBB9)) {
                *(s16 *)(entry + 0xE8) = 0x1000;
            }
            if ((*(s16 *)(entry + 0) == 0) && (*(s16 *)(entry + 0xE8) >= 0xBB9)) {
                *(s16 *)(entry + 0) = 0x1000;
            }
            if (*(s16 *)(entry + 0xD0) == 0) {
                *(s16 *)(entry + 0xD0) = (s16)((*(s16 *)(entry + 0xE8) - *(s16 *)(entry + 0)) / 16);
            }
            *(s16 *)(entry + 0) = (s16)((u16)*(s16 *)(entry + 0) + (u16)*(s16 *)(entry + 0xD0));
        }
    }
}
