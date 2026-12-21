void copySelectMenuSaveEntries(void);
void updateSelectMenuMoji(s32 arg0);
void buildSelectMenuSprites(s32 arg0);
u32 stepSelectMenuText(u32 arg0, u8 *arg1, u32 *arg2);
extern u8 testSpuEvents[];
extern u8 testSpuTransferEvents[];
extern u8 writeMemoryCardFile[];
extern u32 D_801C3B60;
struct S801C3B90 {
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    u8 pad44[0x780];
    s8 f784;
};
extern struct S801C3B50 {
    u8 pad00[0x14];
    u8 pad14[0x2C];
    struct S801C3B90 sub;
} checkMemoryCardFormat;

/* Advances the select-menu loading sequence, stepping through staged data loads based on the current selection index and then updating menu graphics. */ void stepSelectMenuLoadSequence(void) {
    struct S801C3B90 *menuState = &checkMemoryCardFormat.sub;

    switch (menuState->f42) {
    case 0:
        copySelectMenuSaveEntries();
        D_801C3B60 = 0;
        menuState->f42 = 1;
        break;
    case 1:
        stepSelectMenuText(1, testSpuEvents + 0x8 + menuState->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            menuState->f42 = 2;
        }
        break;
    case 2:
        stepSelectMenuText(1, testSpuEvents + 0x26 + menuState->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            menuState->f42 = 3;
        }
        break;
    case 3:
        stepSelectMenuText(1, testSpuEvents + 0x44 + menuState->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            menuState->f42 = 4;
        }
        break;
    case 4:
        stepSelectMenuText(1, testSpuTransferEvents + 0xA + menuState->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            menuState->f42 = 5;
        }
        break;
    case 5:
        stepSelectMenuText(1, testSpuTransferEvents + 0x28 + menuState->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            menuState->f42 = 6;
        }
        break;
    case 6:
        stepSelectMenuText(1, testSpuTransferEvents + 0x46 + menuState->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            if (menuState->f784 == 3 || menuState->f784 == 0) {
                menuState->f42 = 8;
            } else {
                menuState->f42 = 7;
            }
        }
        break;
    case 7:
        stepSelectMenuText(1, writeMemoryCardFile + 0x1C + menuState->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            menuState->f42 = 8;
        }
        break;
    case 8:
        break;
    default:
        break;
    }
    if (D_801C3B60 != 0) {
        D_801C3B60 = 0;
    }
    updateSelectMenuMoji(1);
    buildSelectMenuSprites(0x8D);
}
