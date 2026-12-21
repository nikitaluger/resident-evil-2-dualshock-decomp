/* identical to updateSelectScreenTextSequence in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void initSelectMojiRecords(void);
void buildSelectMojiSprites(s32 arg0);
void buildSelectMenuSprites(s32 arg0);
u32 updateSelectMojiText(u32 arg0, u8 *arg1, u32 *arg2);
extern u8 D_801C35D8[];
extern u8 D_801C3630[];
extern u8 D_801C3678[];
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
} gSelectCameraData;

/**
 * Advances the select-screen description text sequence for the current selection, stepping through
 * text blocks until all required lines have been queued.
 */
void updateSelectScreenTextSequence(void) {
    struct S801C3B90 *work = &gSelectCameraData.sub;

    switch (work->f42) {
    case 0:
        initSelectMojiRecords();
        D_801C3B60 = 0;
        work->f42 = 1;
        break;
    case 1:
        updateSelectMojiText(1, D_801C35D8 + 0x8 + work->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            work->f42 = 2;
        }
        break;
    case 2:
        updateSelectMojiText(1, D_801C35D8 + 0x26 + work->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            work->f42 = 3;
        }
        break;
    case 3:
        updateSelectMojiText(1, D_801C35D8 + 0x44 + work->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            work->f42 = 4;
        }
        break;
    case 4:
        updateSelectMojiText(1, D_801C3630 + 0xA + work->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            work->f42 = 5;
        }
        break;
    case 5:
        updateSelectMojiText(1, D_801C3630 + 0x28 + work->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            work->f42 = 6;
        }
        break;
    case 6:
        updateSelectMojiText(1, D_801C3630 + 0x46 + work->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            if (work->f784 == 3 || work->f784 == 0) {
                work->f42 = 8;
            } else {
                work->f42 = 7;
            }
        }
        break;
    case 7:
        updateSelectMojiText(1, D_801C3678 + 0x1C + work->f784 * 210, &D_801C3B60);
        if (D_801C3B60 != 0) {
            work->f42 = 8;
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
    buildSelectMojiSprites(1);
    buildSelectMenuSprites(0x8D);
}
