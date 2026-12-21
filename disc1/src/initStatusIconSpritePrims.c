extern u16 getClut(s32 x, s32 y);

/**
 * Initializes the four status icon sprite primitives in the work-area pool at 0x8019C000.
 * Sets up two groups of two 8x8 SPRTs (gray, code 0x66) with UVs selected by group index
 * and a shared CLUT, used by the status/file screen icon display.
 */
void initStatusIconSpritePrims(void)
{
    register SprtPrim *prim;
    register u32 group;
    register u32 count;
    register u16 clut;

    prim = (SprtPrim *)0x8019C000;
    group = 2;

    do
    {
        group--;
        count = 2;
        do
        {
            prim->tag[3] = 4;
            prim->code = 0x64;
            prim->code |= 2;
            prim->r0 = 0x80;
            prim->g0 = 0x80;
            prim->b0 = 0x80;
            prim->u0 = 0x30 + group * 8;
            prim->v0 = 0x80;
            prim->w = 8;
            prim->h = 8;
            clut = getClut(0, 489);
            prim->clut = clut;
            prim++;
        } while (--count);
    } while (group);
}
