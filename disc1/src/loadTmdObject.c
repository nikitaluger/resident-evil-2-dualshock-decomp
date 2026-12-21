/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
s32 analyzeTmd();
extern char gTmdVertAddr[];
extern char gTmdNormAddr[];
extern char gTmdPrimAddr[];
extern s32 gTmdPrimCount;

/**
 * Selects one object of a TMD model for the record reader: analyzeTmd resolves the object's vertex,
 * normal and primitive tables (cached in the gTmd* globals) and returns its primitive count, which is
 * cached in gTmdPrimCount.
 */
void loadTmdObject(s32 model, s32 objectIndex) {
    gTmdPrimCount = analyzeTmd(model, objectIndex, gTmdPrimAddr, gTmdVertAddr, gTmdNormAddr);
}
