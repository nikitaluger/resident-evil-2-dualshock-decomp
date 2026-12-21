void addMessageDrawModes(void);
void addPrimitive(void *arg0, void *arg1);
extern u8 gDrawBufferId[];
extern MessageWork *gMessageWork;

/* Builds the GPU sprite packets for the message window text: for each visible
 * character record it writes a 5-word textured sprite packet into the current
 * draw buffer and links it into the ordering table, then adds the window's
 * draw-mode packets.  spriteCount is the number of character records (0x16C
 * for the full window). */
void buildMessageSprites(u32 spriteCount) {
    MessageWork *work;
    SelectMojiRec *sprite;
    SelectSpritePacket *packet;
    SelectMojiRec *spriteEnd;

    work = (MessageWork *)gMessageWork;
    packet = work->buffer[gDrawBufferId[0]];
    sprite = work->sprite;
    spriteEnd = sprite + spriteCount;

    do {
        if (sprite->vis != 0) {
            packet->tag = 0x04000000;
            packet->code = ((s32)sprite->code << 24) + 0x64000000 + sprite->color + ((s32)sprite->color << 8) + ((s32)sprite->color << 16);
            packet->xy = *(s32 *)&sprite->x;
            packet->wh = *(s32 *)&sprite->w;
            packet->uvClut = *(s32 *)&sprite->u;
            addPrimitive(OT_ENTRY(sprite->ot), packet);
            packet++;
        }
        sprite++;
    } while (sprite < spriteEnd);

    addMessageDrawModes();
}
