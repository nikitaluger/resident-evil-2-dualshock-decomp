extern u16 Room_player_flg[];
void setupBowParts(u8 *arg0, s32 arg1);
void Tama_decrease_i(u32 arg0, s32 arg1);

void func_80044044(u8 *pEm) {
    Room_player_flg[0] &= 0xFFFE;
    setupBowParts(pEm, 0);
    setupBowParts(pEm, 1);
    setupBowParts(pEm, 2);
    Tama_decrease_i(*(u16 *)(pEm + 0x10E) & 0xFFF, 0);
    Tama_decrease_i(*(u16 *)(pEm + 0x10E) & 0xFFF, 0);
    Tama_decrease_i(*(u16 *)(pEm + 0x10E) & 0xFFF, 0);
}
