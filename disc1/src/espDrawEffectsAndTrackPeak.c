struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 gPrimFt4Keep[];
extern u8 gCbufId;
extern u32 gPrimFt4Peak;
void EspDrawEffects(void);

/**
 * Draws all ESP effects, then measures how many 40-byte FT4 primitives the current draw buffer
 * consumed (keep pointer minus the buffer base selected by gCbufId, divided by 40) and records the
 * maximum in gPrimFt4Peak.
 */
void espDrawEffectsAndTrackPeak(void) {
    struct SVECTOR Svec;
    register u32 D0;
    register u32 D1;
    register u32 D2;

    (void)Svec;
    EspDrawEffects();
    D0 = *(u32 *)gPrimFt4Keep;
    D1 = (u32)((u8 *)gPrimFt4Keep - 0x7800) + (u32)gCbufId * 0x3C00;
    D2 = 40;
    D0 = (D0 - D1) / D2;
    if (gPrimFt4Peak < D0) {
        gPrimFt4Peak = D0;
    }
}
