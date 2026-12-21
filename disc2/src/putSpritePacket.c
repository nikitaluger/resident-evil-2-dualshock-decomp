s32 makeDrawMode(s32 arg0, s32 arg1, s32 arg2);
s32 makeDrawAreaTopLeft(s16 arg0, s16 arg1);
s32 makeDrawAreaBottomRight(s16 arg0, s16 arg1);
s32 makeDrawOffset(s32 arg0, s32 arg1);
s32 makeTextureWindow(u8 *arg0);
extern s16 g_screenWidth;
extern s16 g_screenHeight;

/**
 * Builds the GPU packet for one 2D sprite into packetBuf: the draw environment
 * commands (drawing area, drawing offset, draw mode, texture window, mask bit)
 * followed by the rectangle primitive itself. The rectangle is clipped to the
 * screen and drawn as a direct fill when it is 64-pixel aligned, otherwise as
 * an offset rectangle. The packet's tag length is filled in at the end.
 */
void putSpritePacket(void *packetBuf, SpriteEnv *sprite) {
    Rect16 rect;
    SpriteEnv *env;
    s32 *packet;
    s32 len;
    u16 clipW;
    s16 clipH;
    s32 colorMid;

    env = sprite;
    packet = (s32 *)packetBuf;
    packet[1] = makeDrawAreaTopLeft(env->clipX, env->clipY);
    packet[2] = makeDrawAreaBottomRight((s16) ((env->clipW + (u16) env->clipX) - 1), (s16) (((u16) env->clipY + env->clipH) - 1));
    packet[3] = makeDrawOffset(env->ofsX, env->ofsY);
    packet[4] = makeDrawMode(env->dfe, env->dtd, env->tpage);
    packet[5] = makeTextureWindow((u8 *)&env->twX);
    packet[6] = 0xE6000000;
    len = 7;
    if (env->isbg != 0)
    {
        rect.x = (u16) env->clipX;
        rect.y = (u16) env->clipY;
        rect.w = env->clipW;
        rect.h = env->clipH;
        if ((s16) rect.w >= 0)
        {
            if ((g_screenWidth - 1) >= (s16) rect.w)
            {
                clipW = rect.w;
            }
            else
            {
                clipW = g_screenWidth - 1;
            }
        }
        else
        {
          clipW = 0;
        }
        rect.w = clipW;
        if ((s16) rect.h >= 0)
        {
            if ((g_screenHeight - 1) >= (s16) rect.h)
            {
                clipH = rect.h;
            }
            else
            {
                clipH = g_screenHeight - 1;
            }
        }
        else
        {
            clipH = 0;
        }
        rect.h = clipH;
        if ((rect.x & 0x3F) || (rect.w & 0x3F))
        {

            rect.x = rect.x - (u16) env->ofsX;
            rect.y = rect.y - (u16) env->ofsY;
            packet[len++] = (env->b0 << 0x10) | (colorMid = (env->g0 << 8) | 0x60000000) | env->r0;
            packet[len++] = *(s32 *) &rect.x;
            packet[len++] = *(s32 *) &rect.w;
            rect.x = rect.x + (u16) env->ofsX;
            rect.y = rect.y + (u16) env->ofsY;
        }
        else
        {

            packet[len++] = 0x02000000 | (env->b0 << 0x10) | (env->g0 << 8) | env->r0;
            packet[len++] = *(s32 *) &rect.x;
            packet[len++] = *(s32 *) &rect.w;
        }
    }
    *(u8 *)((s8 *)packet + 3) = len - 1;
}
