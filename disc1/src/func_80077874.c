struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
};
extern u8 D_800CBC18[];
extern u8 gCbufId;
extern u32 D_800AB218;
void EspDrawEffects(void);

void func_80077874(void) {
    struct SVECTOR Svec;
    register u32 D0;
    register u32 D1;
    register u32 D2;

    (void)Svec;
    EspDrawEffects();
    D0 = *(u32 *)D_800CBC18;
    D1 = (u32)((u8 *)D_800CBC18 - 0x7800) + (u32)gCbufId * 0x3C00;
    D2 = 40;
    D0 = (D0 - D1) / D2;
    if (D_800AB218 < D0) {
        D_800AB218 = D0;
    }
}
