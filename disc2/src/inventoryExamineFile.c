/* identical to func_8006C2B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 g_statusScreenWork[];
extern u8 D_800D5BAC;
extern u8 gItemGetSequenceFlag;
extern u8 D_800D5BBE;
typedef struct { u8 val; u8 pad[3]; } SD4A3C;
extern SD4A3C g_itemIdBySlot[];
extern s32 D_80011BE8[];
extern u8 gSceItemDataBank;
extern u16 gSceItemDataBase;
extern s16 gCdReadFileNo;
extern s32 gCdReadSize;
extern s32 gCdReadPos;
extern u8 gCdReadCheck;
extern s16 gSpriteTexPage;
extern u8 gSceItemChecksumTable[];
extern u8 gItemUseFlags;
extern u8 gItemNameIdTable[];
extern u8 D_800D48A4[];
extern s32 D_80011BE0[];

void drawStatusItemPrim(s32 arg0);
void drawStatusWindowFrame(s32 arg0);
s32 cdReadSectors(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void loadTimImage(s32 arg0);
void initWindowFramePrims(s32 arg0);
void initItemIconSprites(s32 arg0);
s32 startMessage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void soundEffect(s32 arg0, s32 arg1);
void setBitFlag(s32 arg0, u32 arg1);

/**
 * Displays a file item from the inventory: loads the file graphic from CD, animates the file viewer UI
 * in, shows the file's message, waits for dismissal, then animates out and marks the file as read.
 */
void inventoryExamineFile(void) {
    u8 *st;
    s32 fileId;
    s32 messageId;
    s32 unused;

    st = g_statusScreenWork;
    fileId = g_itemIdBySlot[gItemGetSequenceFlag].val;
    messageId = fileId + 0x10;
    D_800D5BBE = 0;
    switch (D_800D5BAC) {
    case 0:
        gCdReadFileNo = 0xAA;
        gCdReadSize = 0x3000;
        gCdReadPos = (gSceItemDataBank << 16) + gSceItemDataBase;
        gCdReadPos += g_itemIdBySlot[st[0xC]].val * 6;
        gCdReadCheck = gSceItemChecksumTable[g_itemIdBySlot[st[0xC]].val];
        cdReadSectors(0xAA, 0x801A0000, 2, (s32)D_80011BE0);
        gSpriteTexPage = 0x817;
        loadTimImage(0x801A0000);
        initWindowFramePrims(0);
        initItemIconSprites(0);
        *(u16 *)((s8 *)st + 0x4E) = 0x102;
        st[5] = 0;
        st[4]++;
        /* fallthrough */
    case 1:
        *(u16 *)((s8 *)st + 0x38) -= 12;
        /* fallthrough */
    case 2:
        if (++st[5] >= 5) {
            st[5] = 0;
            st[4]++;
        }
        *(u16 *)((s8 *)st + 0x38) += 6;
        *(u16 *)((s8 *)st + 0x3A) += 8;
        *(u16 *)((s8 *)st + 0x48) += 8;
        *(u16 *)((s8 *)st + 0x40) -= 6;
        break;
    case 3:
        if (++st[5] >= 7) {
            st[5] = 0;
            st[4]++;
        }
        *(u16 *)((s8 *)st + 0x4E) -= 0xF;
        break;
    case 4:
        *(u16 *)((s8 *)st + 0x4E) -= 0xF;
        *(u16 *)((s8 *)st + 0x38) -= 12;
        /* fallthrough */
    case 5:
        if (++st[5] >= 5) {
            st[5] = 0;
            st[4]++;
        }
        *(u16 *)((s8 *)st + 0x38) += 6;
        *(u16 *)((s8 *)st + 0x3A) -= 8;
        break;
    case 6:
        if (++st[5] >= 9) {
            startMessage(0xAF0010, 0xE400, messageId, 0);
            st[4]++;
        }
        break;
    case 7:
        if ((gItemUseFlags & 0x80) == 0) {
            soundEffect(0x04050000, 0);
            setBitFlag((s32)D_800D48A4, gItemNameIdTable[fileId * 8]);
            st[4] = 8;
            st[5] = 0;
        }
        break;
    case 8:
        *(u16 *)((s8 *)st + 0x38) -= 12;
        /* fallthrough */
    case 9:
        if (++st[5] >= 5) {
            st[5] = 0;
            st[4]++;
        }
        *(u16 *)((s8 *)st + 0x38) += 6;
        *(u16 *)((s8 *)st + 0x3A) += 8;
        break;
    case 10:
        if (++st[5] >= 7) {
            st[5] = 0;
            st[4]++;
        }
        *(u16 *)((s8 *)st + 0x4E) += 0xF;
        break;
    case 11:
        *(u16 *)((s8 *)st + 0x4E) += 0xF;
        *(u16 *)((s8 *)st + 0x38) -= 12;
        /* fallthrough */
    case 12:
        if (++st[5] >= 5) {
            st[5] = 0;
            st[4]++;
        }
        *(u16 *)((s8 *)st + 0x38) += 6;
        *(u16 *)((s8 *)st + 0x3A) -= 8;
        *(u16 *)((s8 *)st + 0x40) += 6;
        break;
    case 13:
        st[4] = 0;
        st[3] = 0;
        st[2] = 0;
        st[5] = 0;
        break;
    }
    drawStatusItemPrim(0);
    drawStatusWindowFrame(0);
}
