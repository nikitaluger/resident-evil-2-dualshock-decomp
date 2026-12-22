extern u8 gGame[];
extern s32 gRoomModelCount;
extern s32 gCurrentModelId;
void Mapping_tim(s32 arg0);

/**
 * Initialises the room's 32 model slots and their textures. For each model in the room's model list it
 * stores the TIM pointer plus two texture-page bytes, uploads each newly seen TIM into VRAM through
 * Mapping_tim, and reuses the previous slot's texture coordinates when consecutive models share the
 * same TIM.
 */
void initRoomModels(void) {
    u8 *game;
    u8 *model;
    s32 count;
    u8 *timDesc;
    s32 timPtr;
    s32 markFlag;
    s32 texX;
    s32 texY;

    game = gGame;
    model = game + 0x413C;
    count = 0x20;
    gRoomModelCount = 0;
    gCurrentModelId = 0;
    do {
        *(s32 *)model = 0;
        *(s8 *)(model + 0x145) = 0;
        model += 0x1F8;
        count -= 1;
    } while (count != 0);
    count = *(u8 *)(*(u8 **)(game + 0x213C) + 2);
    timDesc = *(u8 **)(*(u8 **)(game + 0x213C) + 0x30);
    model = game + 0x413C;
    if (count != 0) {
        markFlag = 0x80000000;
        do {
            texX = *(u8 *)(game + 0x3A08);
            timPtr = *(s32 *)timDesc;
            texY = *(u8 *)(game + 0x3A09);
            *(u8 *)(model + 0x104) = texX;
            *(u8 *)(model + 0x105) = texY;
            if (*(s32 *)(game + 0x2360) != timPtr) {
                *(s32 *)(game + 0x2360) = timPtr;
                if (timPtr != *(s32 *)(game + 0x213C)) {
                    Mapping_tim(timPtr);
                } else {
                    *(s32 *)model = markFlag;
                }
            } else {
                *(u8 *)(model + 0x104) = *(u8 *)(model - 0xF4);
                *(u8 *)(model + 0x105) = *(u8 *)(model - 0xF3);
            }
            model += 0x1F8;
            count -= 1;
            timDesc += 8;
        } while (count != 0);
    }
}
