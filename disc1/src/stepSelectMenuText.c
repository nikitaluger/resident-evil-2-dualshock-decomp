s32 stageSoundEffect(u32 arg0, u32 arg1);
extern struct S801C431C {
    u8 f00;
    u8 f01;
    u8 pad02;
    u8 f03;
    u8 f04[0x8C];
    u8 f90[0x8C];
    u8 f11C;
    u8 f11D;
    u8 pad11E[2];
    void *f120;
    u8 *f124;
} *gSelectMenuWork;

/**
 * Advances select-menu text parsing/typing. Parses control codes from the
 * current text pointer, copies display characters/attributes into the menu text
 * buffers, and reports completion through doneFlag.
 */
u32 stepSelectMenuText(u32 typeOneChar, u8 *text, u32 *doneFlag) {
    u8 *dst;
    u8 emittedChar;
    struct S801C431C *menuText = gSelectMenuWork;

    if (*doneFlag != 0) {
        return 0;
    }
    if (menuText->f120 != text) {
        menuText->f120 = text;
        menuText->f124 = text;
        menuText->f11C = 1;
    }
    if (--menuText->f11C != 0) {
        return 0;
    }
    menuText->f11C = (u8)typeOneChar;
    emittedChar = 0;
    while (*menuText->f124 != 0) {
        switch (*menuText->f124) {
        case 0x5D:
            menuText->f00 = 0;
            menuText->f01++;
            break;
        case 0x5B:
            menuText->f11C = (*++menuText->f124 - 0x30) * 100;
            menuText->f11C += (*++menuText->f124 - 0x30) * 10;
            menuText->f11C += *++menuText->f124 - 0x30;
            menuText->f124++;
            return 0;
        case 0x7C:
            menuText->f11D = *++menuText->f124 - 0x30;
            break;
        default:
            emittedChar = 1;
            dst = (u8 *)menuText + 4 + menuText->f01 * 0x14 + menuText->f00;
            *dst = *menuText->f124;
            dst = (u8 *)menuText + 0x90 + menuText->f01 * 0x14 + menuText->f00;
            *dst = menuText->f11D;
            menuText->f03 = 0x10;
            menuText->f00++;
            break;
        }
        if (menuText->f00 >= 0x14) {
            menuText->f00 = 0;
            menuText->f01++;
        }
        stageSoundEffect(0x04100000, 0);
        menuText->f124++;
        if ((typeOneChar != 0) && (emittedChar != 0)) {
            return 0;
        }
    }
    menuText->f120 = NULL;
    *doneFlag = 1;
    return 1;
}
