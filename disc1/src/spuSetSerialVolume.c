typedef struct {
    short left;
    short right;
} SpuVolume;

typedef struct {
    SpuVolume volume;
    int reverb;
    int mix;
} SpuExtAttr;

typedef struct {
    u32 mask;
    SpuVolume mvol;
    SpuVolume mvolmode;
    SpuVolume mvolx;
    SpuExtAttr cd;
    SpuExtAttr ext;
} SpuCommonAttr;

void SpuSetCommonAttr(SpuCommonAttr *attr);

/**
 * Sets CD (port 0) or external (port 1) serial audio volume via SpuSetCommonAttr.
 * Left/right levels are clamped to 0x7F and scaled by 0x102 into SPU volume units.
 */
void spuSetSerialVolume(s32 port, s16 left, s16 right) {
    SpuCommonAttr attr;
    s16 volL;
    s16 volR;

    volL = left;
    volR = right;
    if (!(port & 0xFF)) {
        attr.mask = 0xC0;
        if (left >= 0x80) {
            volL = 0x7F;
        }
        if (right >= 0x80) {
            volR = 0x7F;
        }
        attr.cd.volume.left = volL * 0x102;
        attr.cd.volume.right = volR * 0x102;
    }
    if ((port & 0xFF) == 1) {
        attr.mask = 0xC00;
        if (volL >= 0x80) {
            volL = 0x7F;
        }
        if (volR >= 0x80) {
            volR = 0x7F;
        }
        attr.ext.volume.left = volL * 0x102;
        attr.ext.volume.right = volR * 0x102;
    }
    SpuSetCommonAttr(&attr);
}
