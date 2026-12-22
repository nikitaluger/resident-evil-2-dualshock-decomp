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
extern u8 *gCurrentActor;
extern struct G_OT g_titleOtBase;
void buildDrMovePrim(s32 *arg0, struct RECT *arg1, u32 arg2, u32 arg3);

/**
 * Plays a timed sprite-frame sequence: when the countdown reaches zero it advances the sequence index
 * (wrapping at the 0xFF terminator), reloads the timer from the sequence, builds a textured sprite
 * primitive from the frame descriptor and links it into the ordering table for the current draw
 * buffer. The countdown is decremented on every call.
 */
void updateFrameSequence(u8 *spriteTable, u8 *sequence, s32 *prim, u8 *timerPtr, u8 *seqIndexPtr) {
    u8 timer;
    u8 *sprite;
    u32 tpage;
    u32 vOffset;
    struct RECT rect;

    timer = *timerPtr;
    if (timer == 0) {
        timer = *seqIndexPtr;
        *seqIndexPtr = timer + 1;
        if (sequence[(u8)(timer + 1) * 2] == 0xFF) {
            *seqIndexPtr = 0;
        }
        *timerPtr = sequence[*seqIndexPtr * 2 + 1];
        tpage = ((u8 *)gCurrentActor)[0x104];
        sprite = spriteTable + sequence[*seqIndexPtr * 2] * 8;
        vOffset = 0;
        if (0xF < tpage) {
            tpage -= 0x10;
            vOffset = 0x100;
        }
        tpage <<= 6;
        rect.x = sprite[0] + (tpage + sprite[4] * 0x40);
        rect.y = sprite[1] + vOffset;
        rect.w = sprite[2];
        rect.h = sprite[3];
        tpage += sprite[5] * 0x40;
        buildDrMovePrim(prim, &rect, tpage + sprite[6], sprite[7] | vOffset);
        {
            u8 *cid = g_titleOtBase.Ot2 + 0x3B0;
            u8 *ot = g_titleOtBase.Ot2;
            u32 *e = (u32 *)(ot + cid[0] * 64);
            prim[0] = (prim[0] & 0xFF000000) | (*e & 0xFFFFFF);
            *(u32 *)(ot + cid[0] * 64) = (*(u32 *)(ot + cid[0] * 64) & 0xFF000000) | ((u32)prim & 0xFFFFFF);
        }
        do {
            timer = *timerPtr;
        } while (0);
    }
    *timerPtr = timer - 1;
}
