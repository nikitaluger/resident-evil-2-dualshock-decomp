extern u8 gDrawBufferId[];
extern s32 *g_selectMojiWork;
void addPrimitive(void *arg0, void *arg1);
void appendSelectDrawModes(void);

/** Builds the select-screen text sprites: walks the decoded character records and,
 * for every visible one, writes a four-word sprite packet (code/colour, position,
 * UV/CLUT, size) into the current draw buffer's packet area and links it into that
 * buffer's ordering table.  Finally appends the draw-mode packets. */
void buildSelectMenuSprites(u32 nRec) {
    SelectScreenWork *pWork;
    SelectMojiRec *pRec;
    SelectSpritePacket *pPkt;
    SelectMojiRec *pRecEnd;

    pWork = (SelectScreenWork *)g_selectMojiWork;
    pPkt = &pWork->sprite[gDrawBufferId[0]][0];
    pRec = pWork->moji.Rec;
    pRecEnd = pRec + nRec;

    do {
        if (pRec->vis != 0) {
            pPkt->tag = 0x04000000;
            pPkt->code = ((s32)pRec->code << 24) + 0x64000000 + (u8)pRec->color + ((s32)pRec->color << 8) + ((s32)pRec->color << 16);
            pPkt->xy = *(u32 *)&pRec->x;
            pPkt->wh = *(u32 *)&pRec->w;
            pPkt->uvClut = *(u32 *)&pRec->u;
            addPrimitive(SELECT_OT_ENTRY(pRec->ot), pPkt);
            pPkt++;
        }
        pRec++;
    } while (pRec < pRecEnd);

    appendSelectDrawModes();
}
