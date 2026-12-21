struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
struct G_OT {
    u8 pad[4];
    u8 Ot2[0x3B0];
    u8 Cbuf_id;
};
extern u8 *gPlayerEm;
extern struct G_OT G_pOt1;
void buildMoveImagePrim(s32 *arg0, struct RECT *arg1, u32 arg2, u32 arg3);

/**
 * Draws one frame of an animation sequence: when the frame timer expires it advances the sequence
 * number (wrapping at the 0xFF terminator), builds the sprite rect and u/v from the 8-byte frame
 * descriptor, emits the primitive and links it into the ordering table for the active buffer. The
 * per-frame timer is decremented on every call.
 */
void updateFrameSequence(u8 *frameData, u8 *seqTable, s32 *prim, u8 *frameTimer, u8 *seqNo) {
    u8 timerVal;
    u8 *frameDesc;
    u32 tpage;
    u32 yOffset;
    struct RECT rect;

    timerVal = *frameTimer;
    if (timerVal == 0) {
        timerVal = *seqNo;
        *seqNo = timerVal + 1;
        if (seqTable[(u8)(timerVal + 1) * 2] == 0xFF) {
            *seqNo = 0;
        }
        *frameTimer = seqTable[*seqNo * 2 + 1];
        tpage = ((u8 *)gPlayerEm)[0x104];
        frameDesc = frameData + seqTable[*seqNo * 2] * 8;
        yOffset = 0;
        if (0xF < tpage) {
            tpage -= 0x10;
            yOffset = 0x100;
        }
        tpage <<= 6;
        rect.x = frameDesc[0] + (tpage + frameDesc[4] * 0x40);
        rect.y = frameDesc[1] + yOffset;
        rect.w = frameDesc[2];
        rect.h = frameDesc[3];
        tpage += frameDesc[5] * 0x40;
        buildMoveImagePrim(prim, &rect, tpage + frameDesc[6], frameDesc[7] | yOffset);
        {
            u8 *pCbufId = G_pOt1.Ot2 + 0x3B0;
            u8 *otBase = G_pOt1.Ot2;
            u32 *otEntry = (u32 *)(otBase + pCbufId[0] * 64);
            prim[0] = (prim[0] & 0xFF000000) | (*otEntry & 0xFFFFFF);
            *(u32 *)(otBase + pCbufId[0] * 64) = (*(u32 *)(otBase + pCbufId[0] * 64) & 0xFF000000) | ((u32)prim & 0xFFFFFF);
        }
        do {
            timerVal = *frameTimer;
        } while (0);
    }
    *frameTimer = timerVal - 1;
}
