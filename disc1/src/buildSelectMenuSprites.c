void addPrimToList(void *ot, void *prim);
void initSelectMenuDrawModes(void);

extern u8 gCbufId[];
extern s32 *gSelectMenuWork;

/* Double-buffered packet area of the select-menu work block. */
typedef struct {
    u8 pad[0xAB8];
    u8 packet[2][0xB04];
} SelectMenuPacketArea;

/* One 16-byte sprite command queued in the select-menu command list. */
typedef struct {
    s32 xy;        /* 0x0: sprite X/Y */
    s32 wh;        /* 0x4: sprite width/height */
    s32 uvClut;    /* 0x8: texture page and CLUT */
    u8 otIndex;    /* 0xC: ordering-table bucket */
    u8 colorCode;  /* 0xD: added to the primitive code byte */
    u8 color;      /* 0xE: grey level for R, G and B */
    u8 enabled;    /* 0xF: 0 skips this command */
} SelectMenuCmd;

/**
 * Converts the queued select-menu sprite commands into GPU sprite primitives in
 * the current double buffer's packet area, links each primitive into the
 * ordering table, and then (re)initialises the draw-mode primitives.
 */
void buildSelectMenuSprites(u32 nPacket) {
    u8 *pWork;
    SelectMenuCmd *pCmd;
    s32 *pPkt;
    SelectMenuCmd *pEnd;

    pWork = (u8 *) gSelectMenuWork;
    pPkt = (s32 *) &((SelectMenuPacketArea *) pWork)->packet[gCbufId[0]];
    pCmd = (SelectMenuCmd *) (pWork + 0x128);
    pEnd = (SelectMenuCmd *) ((u8 *) pCmd + nPacket * 0x10);

    do {
        if (pCmd->enabled != 0) {
            pPkt[0] = 0x04000000;
            pPkt[1] = ((s32) pCmd->colorCode << 24) + 0x64000000 + pCmd->color + ((s32) pCmd->color << 8) + ((s32) pCmd->color << 16);
            pPkt[2] = pCmd->xy;
            pPkt[4] = pCmd->wh;
            pPkt[3] = pCmd->uvClut;
            addPrimToList((void *) ((gCbufId[0] << 12) + (s32) (&gCbufId[0] - 0x23B4) + pCmd->otIndex * 4), pPkt);
            pPkt += 5;
        }
        pCmd++;
    } while (pCmd < pEnd);

    initSelectMenuDrawModes();
}
