s32 getTPage(s32 tp, s32 abr, s32 x, s32 y);
s32 computeClut(s32 x, s32 y);
void setSemiTrans(void *prim, s32 abe);

extern PolyEff g_polyEff;
extern ShortVec3 g_polyEffSv4[4];

/**
 * Initialises the static polygon-effect quad pair: makes both texture quads
 * semi-transparent, gives them their texture page and CLUT, sets the four UV
 * corners and the grey vertex-colour ramp of each, clears the rotation and
 * position fields, and points the entry at its four-corner vertex template.
 */
void initPolyEffPrims(void) {
    setSemiTrans(&g_polyEff.prim[0], 1);
    setSemiTrans(&g_polyEff.prim[1], 1);
    g_polyEff.prim[0].tpage = getTPage(2, 0, 0x40, 0xF0);
    g_polyEff.prim[0].clut = computeClut(0, 0x1E2);
    g_polyEff.prim[1].tpage = getTPage(2, 0, 0x40, 0);
    g_polyEff.prim[1].clut = computeClut(0, 0x1E2);
    g_polyEff.prim[0].u0 = 0x20;
    g_polyEff.prim[0].v0 = 0x20;
    g_polyEff.prim[0].v1 = 0x20;
    g_polyEff.prim[0].u2 = 0x20;
    g_polyEff.prim[1].u0 = 0x20;
    g_polyEff.prim[1].v0 = 0x20;
    g_polyEff.prim[0].u1 = 0xA0;
    g_polyEff.prim[1].v1 = 0x20;
    g_polyEff.prim[1].u2 = 0x20;
    g_polyEff.prim[0].v2 = 0xA0;
    g_polyEff.prim[0].u3 = 0xA0;
    g_polyEff.prim[0].v3 = 0xA0;
    g_polyEff.prim[1].u1 = 0xA0;
    g_polyEff.prim[1].v2 = 0xA0;
    g_polyEff.prim[1].u3 = 0xA0;
    g_polyEff.prim[1].v3 = 0xA0;
    g_polyEff.prim[0].color0 &= 0xFF000000;
    g_polyEff.prim[0].color1 = (g_polyEff.prim[0].color1 & 0xFF000000) | 0x404040;
    g_polyEff.prim[0].color2 = (g_polyEff.prim[0].color2 & 0xFF000000) | 0x808080;
    g_polyEff.prim[0].color3 = (g_polyEff.prim[0].color3 & 0xFF000000) | 0xF0F0F0;
    g_polyEff.prim[1].color0 &= 0xFF000000;
    g_polyEff.prim[1].color1 = (g_polyEff.prim[1].color1 & 0xFF000000) | 0x404040;
    g_polyEff.prim[1].color2 = (g_polyEff.prim[1].color2 & 0xFF000000) | 0x808080;
    g_polyEff.prim[1].color3 = (g_polyEff.prim[1].color3 & 0xFF000000) | 0xF0F0F0;
    g_polyEff.cdirX = 0;
    g_polyEff.cdirY = 0;
    g_polyEff.cdirZ = 0;
    g_polyEff.posX = 0;
    g_polyEff.posY = 0;
    g_polyEff.posZ = 0;
    g_polyEff.pSv4 = g_polyEffSv4;
}
