/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gSlideOtBase;
extern s32 *gSlideOtEntry;

/* Merges gSlideOtBase's low 24 bits into *gSlideOtEntry, preserving the entry's top byte. Used by slide/end-line effects to build OT values. */ void mergeSlideOtValue(void) {
    *gSlideOtEntry = (*gSlideOtEntry & 0xFF000000) | (gSlideOtBase & 0xFFFFFF);
}
