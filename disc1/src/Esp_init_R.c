void registerEspEffects(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3);
void espLoadTextures(s32 *arg0, s32 *arg1);
extern s32 *pEspdt[];
extern s32 *pEspmv[];
extern u8 espEffectIds[];
extern char gEspSlots[];
extern void *gCurrentRoom;

/**
 * Resets room ESP slot state and dynamic effect tables, then loads the room's ESP effect data and
 * textures when the room provides them.
 */
u8 Esp_init_R(void) {
    u8 effectId;
    u8 hasMore;
    s32 *roomEspData;
    u32 idx;
    s32 slotOffset;

    idx = 0x60;
    slotOffset = 0x2E80;
    do {
        slotOffset -= 0x7C;
        idx -= 1;
        *(u16 *)((s8 *)&gEspSlots[0x18] + slotOffset) = 0;
    } while (idx != 0);

    idx = 8;
    do {
        effectId = espEffectIds[idx];
        if (effectId == 0xFF) {
            idx = 0x10;
        } else {
            pEspdt[effectId] = (s32 *)-1;
            pEspmv[effectId] = (s32 *)-1;
            espEffectIds[idx] = 0xFF;
            idx++;
        }
        hasMore = idx < 0x10;
    } while (hasMore);

    roomEspData = *(s32 **)((s8 *)gCurrentRoom + 0x50);
    if ((roomEspData != NULL) && (*roomEspData != -1)) {
        registerEspEffects(roomEspData, *(s32 **)((s8 *)gCurrentRoom + 0x54), roomEspData, 8);
        espLoadTextures(*(s32 **)((s8 *)gCurrentRoom + 0x5C), *(s32 **)((s8 *)gCurrentRoom + 0x58));
    }
}
