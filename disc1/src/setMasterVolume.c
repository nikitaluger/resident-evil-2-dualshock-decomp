struct SsMVol {
    s32 mode;
    s16 left;
    s16 right;
    u8 pad[0x20];
};
void SpuSetCommonAttr(struct SsMVol *arg0, s16 arg1);

/**
 * Sets the master sound volume: builds an SsMVol attribute block (mode 3, left/right
 * channels scaled by 0x81) and applies it through SpuSetCommonAttr.
 */
void setMasterVolume(s16 leftVolume, s16 rightVolume) {
    struct SsMVol volAttr;

    volAttr.mode = 3;
    volAttr.left = leftVolume * 0x81;
    volAttr.right = rightVolume * 0x81;
    SpuSetCommonAttr(&volAttr, rightVolume);
}
