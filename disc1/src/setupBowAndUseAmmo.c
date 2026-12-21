extern u16 Room_player_flg[];
void setupBowParts(u8 *arg0, s32 arg1);
void Tama_decrease_i(u32 arg0, s32 arg1);

/**
 * Clears the player attack-state flag, initialises the three bow parts (centre, right and left) and
 * calls the ammo/item-use routine three times for the equipped item id. Runs when the bow gun is
 * fired.
 */
void setupBowAndUseAmmo(u8 *pEm) {
    Room_player_flg[0] &= 0xFFFE;
    setupBowParts(pEm, 0);
    setupBowParts(pEm, 1);
    setupBowParts(pEm, 2);
    Tama_decrease_i(*(u16 *)(pEm + 0x10E) & 0xFFF, 0);
    Tama_decrease_i(*(u16 *)(pEm + 0x10E) & 0xFFF, 0);
    Tama_decrease_i(*(u16 *)(pEm + 0x10E) & 0xFFF, 0);
}
