extern CcWork g_ccWork;
extern CcRenderWork g_ccRenderWork;
void updateCcFrameCounter(void *, void *, unsigned int);
void updateCcTextureFrame(void *, void *, unsigned int);
void buildDrMovePrim(void *, void *, unsigned int, unsigned int);
void addPrimitive(void *, void *);

/** Draws the active CC sprite parts: for each part, advances its frame counter
 * or texture frame when its control byte asks for it, builds the sprite packet
 * for the current draw buffer at the part's screen position, and links it into
 * that buffer's ordering table. */
void updateCcParts(void) {
    CcPart *pPart;
    u32 *pPacket;
    RectS16 *pRect;
    u32 *pOt;
    u32 i;
    u32 count;
    u32 buf;
    u32 x;
    u32 y;
    u8 ctrl;

    count = g_ccWork.partCount;
    if (count == 0) {
        return;
    }
    buf = g_ccRenderWork.drawBufferId;
    pPart = g_ccWork.parts;
    pOt = g_ccRenderWork.ot[buf];
    i = 0;
    do {
        pPacket = pPart->packet[buf];
        pRect = &pPart->rect[buf];
        ctrl = pPart->anim.ctrl;
        if ((ctrl & 0x80) != 0) {
            updateCcFrameCounter(pPart, pRect, ctrl & 0x7F);
            x = 0x130;
            y = i + 0x1E0;
            buildDrMovePrim(pPacket, pRect, x, y);
        } else if ((ctrl & 0x40) != 0) {
            updateCcTextureFrame(pPart, pRect, ctrl & 0xBF);
            x = pPart->posX;
            y = pPart->posY;
            buildDrMovePrim(pPacket, pRect, x, y);
        }
        addPrimitive(pOt, pPacket);
        pPart++;
    } while (++i < count);
}
