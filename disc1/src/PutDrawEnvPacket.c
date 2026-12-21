typedef struct DrawEnvRect {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} DrawEnvRect;

typedef struct DrawEnvInput {
    DrawEnvRect clip;
    s16 ofs[2];
    DrawEnvRect tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0;
    u8 g0;
    u8 b0;
} DrawEnvInput;

s32 makeClipStart(s16 arg0, s16 arg1);
s32 makeClipEnd(s16 arg0, s16 arg1);
s32 makeDrawOffset(s32 arg0, s32 arg1);
s32 makeTexWindow(u8 *arg0);
extern s16 gGpuScreenW;
extern s16 gGpuScreenH;

/**
 * Builds a DR_ENV GPU command packet from a DRAWENV, emitting clip, offset,
 * draw mode, texture window, and mask-bit primitives, plus an optional
 * background clear rectangle (VRAM fill when aligned, tile when not).
 */
void PutDrawEnvPacket(void *dr_env, DrawEnvInput *env) {
    DrawEnvRect rect;
    DrawEnvInput *src;
    s32 *dst;
    s32 len;
    u16 clampedW;
    s16 clampedH;
    s32 bg1;
    s32 rgbCode;

    src = env;
    dst = (s32 *)dr_env;
    dst[1] = makeClipStart(src->clip.x, src->clip.y);
    dst[2] = makeClipEnd((s16) ((src->clip.w + (u16) src->clip.x) - 1), (s16) (((u16) src->clip.y + src->clip.h) - 1));
    dst[3] = makeDrawOffset(src->ofs[0], src->ofs[1]);
    dst[4] = get_mode(src->dfe, src->dtd, src->tpage);
    dst[5] = makeTexWindow((u8 *)src + 0xC);
    dst[6] = 0xE6000000;
    len = 7;
    if (src->isbg != 0)
    {
        rect.x = (u16) src->clip.x;
        rect.y = (u16) src->clip.y;
        rect.w = src->clip.w;
        rect.h = src->clip.h;
        if ((s16) rect.w >= 0)
        {
            if ((gGpuScreenW - 1) >= (s16) rect.w)
            {
                clampedW = rect.w;
            }
            else
            {
                clampedW = gGpuScreenW - 1;
            }
        }
        else
        {
          clampedW = 0;
        }
        rect.w = clampedW;
        if ((s16) rect.h >= 0)
        {
            if ((gGpuScreenH - 1) >= (s16) rect.h)
            {
                clampedH = rect.h;
            }
            else
            {
                clampedH = gGpuScreenH - 1;
            }
        }
        else
        {
            clampedH = 0;
        }
        rect.h = clampedH;
        if ((rect.x & 0x3F) || (rect.w & 0x3F))
        {

            rect.x = rect.x - (u16) src->ofs[0];
            rect.y = rect.y - (u16) src->ofs[1];
            dst[len++] = (src->b0 << 0x10) | (rgbCode = (src->g0 << 8) | 0x60000000) | src->r0;
            dst[len++] = *(s32 *) &rect.x;
            dst[len++] = *(s32 *) &rect.w;
            rect.x = rect.x + (u16) src->ofs[0];
            rect.y = rect.y + (u16) src->ofs[1];
        }
        else
        {

            dst[len++] = 0x02000000 | (src->b0 << 0x10) | (src->g0 << 8) | src->r0;
            dst[len++] = *(s32 *) &rect.x;
            dst[len++] = *(s32 *) &rect.w;
        }
    }
    *(u8 *)((s8 *)dst + 3) = len - 1;
}
