/* identical to func_8007EB4C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* The first fields of the Psy-Q SpuCommonAttr, as used by setSpuCommonAttr. */
struct SpuCommonAttr {
    s32 mask;
    u8 pad0[0xC];
    s16 cdLeft;
    s16 cdRight;
    u8 pad1[8];
    s16 extLeft;
    s16 extRight;
    u8 pad2[8];
};
void setSpuCommonAttr(struct SpuCommonAttr *attr);

/**
 * Sets a stereo SPU common-attribute volume: clamps each channel to 0..0x7F
 * and scales it by 0x102, updating the CD volume for kind 0 or the external
 * input volume for kind 1, then applies it with setSpuCommonAttr.
 */
void setSpuCommonVolume(s32 attrKind, s16 left, s16 right) {
    struct SpuCommonAttr attr;
    s16 leftVol;
    s16 rightVol;

    leftVol = left;
    rightVol = right;
    if (!(attrKind & 0xFF)) {
        attr.mask = 0xC0;
        if (left >= 0x80) {
            leftVol = 0x7F;
        }
        if (right >= 0x80) {
            rightVol = 0x7F;
        }
        attr.cdLeft = leftVol * 0x102;
        attr.cdRight = rightVol * 0x102;
    }
    if ((attrKind & 0xFF) == 1) {
        attr.mask = 0xC00;
        if (leftVol >= 0x80) {
            leftVol = 0x7F;
        }
        if (rightVol >= 0x80) {
            rightVol = 0x7F;
        }
        attr.extLeft = leftVol * 0x102;
        attr.extRight = rightVol * 0x102;
    }
    setSpuCommonAttr(&attr);
}
